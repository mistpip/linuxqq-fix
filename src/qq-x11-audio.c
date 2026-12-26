/*
 * libqq-x11-audio.so — 修复 Linux QQ 语音通话麦克风 ~3 秒延迟（X11 模式专用轻量库）
 *
 * Wayland 模式下该修复由 libqq-wl-portal.so 完成；X11 模式下不加载 libqq-wl-portal.so，
 * 由本库单独拦截 libAVSDKPlugin.so 的 pa_stream_connect_record()，将默认 2000 ms
 * 的录音缓冲设为 QQ_VOICE_LATENCY_MSEC（默认 30 ms；设为 0 关闭）。
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct pa_stream pa_stream;
typedef struct pa_sample_spec pa_sample_spec;

typedef struct pa_buffer_attr {
    uint32_t maxlength;
    uint32_t tlength;
    uint32_t prebuf;
    uint32_t minreq;
    uint32_t fragsize;
} pa_buffer_attr;

#define PA_STREAM_ADJUST_LATENCY 0x2000U

typedef int (*fn_pa_stream_connect_record)(
    pa_stream *s,
    const char *dev,
    const pa_buffer_attr *attr,
    int flags);
typedef const pa_sample_spec *(*fn_pa_stream_get_sample_spec)(const pa_stream *s);
typedef size_t (*fn_pa_usec_to_bytes)(uint64_t t, const pa_sample_spec *spec);

static int voice_latency_msec(void) {
    const char *pulse_env = getenv("PULSE_LATENCY_MSEC");
    if (pulse_env && pulse_env[0] != '\0')
        return 0;

    const char *env = getenv("QQ_VOICE_LATENCY_MSEC");
    if (!env || env[0] == '\0')
        return 30;

    char *end = NULL;
    long v = strtol(env, &end, 10);
    if (end == env || v <= 0)
        return 0;
    if (v > 2000)
        v = 2000;
    return (int)v;
}

static int caller_is_avsdk(void *ret_addr) {
    Dl_info info;
    if (!ret_addr || !dladdr(ret_addr, &info) || !info.dli_fname)
        return 0;
    return strstr(info.dli_fname, "libAVSDKPlugin") != NULL;
}

int pa_stream_connect_record(
    pa_stream *s,
    const char *dev,
    const pa_buffer_attr *attr,
    int flags)
{
    static fn_pa_stream_connect_record real_connect = NULL;
    static fn_pa_stream_get_sample_spec real_get_spec = NULL;
    static fn_pa_usec_to_bytes real_usec_to_bytes = NULL;

    if (!real_connect) {
        real_connect = (fn_pa_stream_connect_record)dlsym(RTLD_NEXT, "pa_stream_connect_record");
        real_get_spec = (fn_pa_stream_get_sample_spec)dlsym(RTLD_NEXT, "pa_stream_get_sample_spec");
        real_usec_to_bytes = (fn_pa_usec_to_bytes)dlsym(RTLD_NEXT, "pa_usec_to_bytes");
    }
    if (!real_connect)
        return -1;

    int msec = voice_latency_msec();
    void *ret_addr = __builtin_return_address(0);

    if (msec > 0 && s && real_get_spec && real_usec_to_bytes && caller_is_avsdk(ret_addr)) {
        int no_frag = (!attr || attr->fragsize == 0 || attr->fragsize == (uint32_t)-1);
        if (no_frag) {
            const pa_sample_spec *spec = real_get_spec(s);
            if (spec) {
                size_t bytes = real_usec_to_bytes((uint64_t)msec * 1000ULL, spec);
                if (bytes > 0 && bytes < UINT32_MAX) {
                    pa_buffer_attr patched;
                    if (attr) {
                        patched = *attr;
                    } else {
                        patched.maxlength = (uint32_t)-1;
                        patched.tlength = (uint32_t)-1;
                        patched.prebuf = (uint32_t)-1;
                        patched.minreq = (uint32_t)-1;
                    }
                    patched.fragsize = (uint32_t)bytes;
                    flags |= (int)PA_STREAM_ADJUST_LATENCY;

                    fprintf(stderr,
                            "[qq-x11-audio pid=%ld] voice capture: libAVSDKPlugin gave no fragsize, using %zu bytes = %d ms\n",
                            (long)getpid(), bytes, msec);
                    return real_connect(s, dev, &patched, flags);
                }
            }
        }
    }

    return real_connect(s, dev, attr, flags);
}
