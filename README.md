# linuxqq-fix

基于 [SHORiN-KiWATA/linuxqq-wayland-fix](https://github.com/SHORiN-KiWATA/linuxqq-wayland-fix) 的 Fork，新增 **X11 / Wayland 自动检测与原生 X11 模式支持**。

同一个启动器（`linuxqq-fix` / `linuxqq-wayland-fix`）和应用菜单快捷方式「**QQ（修复版）**」会自动识别当前桌面会话：
- **X11 会话**：自动以 `--ozone-platform=x11` 原生启动，跳过 Wayland 专属 Hook，提供全部跨平台增强功能及独立的语音通话低延迟修复。
- **Wayland 会话**：完整保留上游的全部 Wayland 修复（屏幕共享、共享电脑声音、剪贴板、截图、输入法浮窗等）与通用增强功能。

## 本 Fork 新增 / 调整内容

- **自动会话检测**：根据 `WAYLAND_DISPLAY` / `XDG_SESSION_TYPE` 自动切换 X11 或 Wayland 模式，也可通过 `QQ_FIX_BACKEND=auto|wayland|x11` 手动指定。
- **独立 X11 语音延迟修复库（`libqq-x11-audio.so`）**：X11 下不加载 `libqq-wl-portal.so`，由轻量级 `libqq-x11-audio.so` 单独拦截 `libAVSDKPlugin.so` 的录音缓冲，消除语音通话 3 秒延迟。
- **X11 闪传剪贴板适配**：X11 下复制闪传图片与链接直接使用 Electron 原生剪贴板，不再尝试调用 Wayland 剪贴板桥或 `wl-copy`。
- **双模式自检与统一入口**：`--doctor` 适配 X11 环境检查；应用菜单快捷方式统一为「**QQ（修复版）**」，并提供 `linuxqq-fix` 命令别名。

## 功能一览

### X11 / Wayland 通用增强

| 功能 | 说明 | 控制环境变量 |
| --- | --- | --- |
| **语音消息播放与转文字** | 恢复语音气泡原生播放、暂停、拖动进度与右键转文字 | `QQ_PTT_FIX_DISABLE=1` |
| **语音消息录制与发送** | 聊天工具栏增加麦克风按钮，支持直接录制并发送语音 | `QQ_PTT_SEND_DISABLE=1` |
| **语音通话低延迟** | 将语音通话麦克风缓冲从默认 2 秒降为 30 ms（延迟降至约 0.2～0.5 秒） | `QQ_VOICE_LATENCY_MSEC=30`（`0` 关闭） |
| **闪传卡片与发送闪传** | 将 `qfile.qq.com` 链接渲染为文件卡片，支持预览/复制/下载；文件菜单增加「发送闪传」 | `QQ_FLASHCARD_DISABLE=1` |
| **图片文件直接预览** | 未下载（或下载后已删除）的图片文件直接显示缩略图，双击即可预览 | `QQ_FILE_THUMB_DISABLE=1` |
| **链接预览卡片** | 为消息中的链接（bilibili、GitHub、YouTube 等）生成预览卡片 | `QQ_LINKCARD_DISABLE=1`、`QQ_LINKCARD_FETCH=known\|all\|tencent` |
| **群成员移出并拉黑** | 群主/管理员右键群成员菜单增加「移出本群并拉黑」 | `QQ_KICKBLOCK_DISABLE=1` |
| **会话列表多选移除** | 会话右键菜单增加「多选」，支持 Shift 连选与批量移除 | `QQ_MULTIREMOVE_DISABLE=1` |
| **悬停显示发送时间** | 鼠标悬停在消息任意位置立即显示发送时间 | `QQ_HOVERTIME_DISABLE=1` |

### Wayland 专属修复（仅在 Wayland 会话下启用）

- **屏幕共享与共享电脑声音**：走 PipeWire + `xdg-desktop-portal` 原生路径。
- **剪贴板修复**：通过 `data-control` 协议直接读写 Wayland 剪贴板（KDE 默认关闭，使用 Plasma 自带同步）。
- **截图防闪退**：通过合成器截屏协议（`ext-image-copy-capture` / `wlr-screencopy`）、KWin ScreenShot2 或 GNOME Portal 完成截图。
- **窗口与输入法修补**：共享边框隐藏、HEVC 等不支持视频转交系统播放器、平铺合成器内置浏览器窗口尺寸与共享工具栏位置修复、fcitx5 输入法浮窗位置修复、系统深浅色实时同步。

> 各模块的技术实现细节与深入排错可参考继承自上游的文档：[docs/原理详解.md](docs/原理详解.md)、[docs/闪传卡片渲染.md](docs/闪传卡片渲染.md)、[docs/链接预览卡片.md](docs/链接预览卡片.md)、[docs/常见问题与排错.md](docs/常见问题与排错.md)。

## 安装

需先安装原生版 Linux QQ（[官方下载](https://im.qq.com/linuxqq/)）或 AppImage 版（不支持 Flatpak 等沙盒版）。

### 从 Releases 安装（Debian / Ubuntu / Mint / Fedora / Arch）

从本仓库的 [Releases](https://github.com/mistpip/linuxqq-fix/releases) 下载对应发行版与架构的安装包：

```bash
sudo apt install ./linuxqq-wayland-fix_*debian12_amd64.deb     # Debian 12+ / Linux Mint
sudo apt install ./linuxqq-wayland-fix_*ubuntu24.04_amd64.deb  # Ubuntu 24.04+
sudo dnf install ./linuxqq-wayland-fix-*.fc43.x86_64.rpm       # Fedora 43+
sudo pacman -U ./linuxqq-wayland-fix-*.pkg.tar.zst             # Arch（需先安装 linuxqq）
```

> arm64 设备请下载对应的 `arm64` / `aarch64` 安装包。

### 从源码编译安装

构建依赖：C 编译器、`make`、`pkg-config`、`wayland-scanner`，以及 `glib2 (gio)`、`libX11`、`libwayland-client`、`libpulse`、`libpipewire-0.3` 的开发头文件（后两者仅编译期使用头文件，运行时不依赖）。

```bash
make
sudo make install PREFIX=/usr
```

### NixOS（Flake）

```nix
{
  inputs.linuxqq-fix.url = "github:mistpip/linuxqq-fix";

  outputs = { self, nixpkgs, linuxqq-fix, ... }: {
    nixosConfigurations.host = nixpkgs.lib.nixosSystem {
      modules = [
        linuxqq-fix.nixosModules.default
        {
          nixpkgs.config.allowUnfree = true;
          programs.linuxqq-wayland-fix.enable = true;
        }
      ];
    };
  };
}
```

## 使用方法

1. 安装后请先**完全退出当前正在运行的 QQ**（包含系统托盘图标）。
2. 从应用菜单打开「**QQ（修复版）**」，或在终端运行：

```bash
linuxqq-fix            # 自动检测 X11 / Wayland 启动（等同于 linuxqq-wayland-fix）
linuxqq-fix --doctor   # 检查当前环境与注入状态
linuxqq-fix --help     # 查看全部可用环境变量与参数
```

### 覆盖应用菜单中原有的「QQ」快捷方式（可选）

```bash
linuxqq-fix install    # 将原生「QQ」入口改为启动修复版，并隐藏多余的「QQ（修复版）」
linuxqq-fix uninstall  # 恢复原生「QQ」入口
```

该操作只在 `~/.local/share/applications/` 中写入用户级快捷方式，不会修改系统文件。卸载本软件包前请先执行 `linuxqq-fix uninstall`。

## 常用环境变量

| 环境变量 | 说明 |
| --- | --- |
| `QQ_FIX_BACKEND` | 运行模式：`auto`（默认，自动检测）\| `wayland` \| `x11` |
| `QQ_WAYLAND_FIX_QQ` | 手动指定 QQ 可执行文件或 AppImage 路径 |
| `QQ_WAYLAND_FIX_LOG` | 日志文件路径（默认 `$XDG_RUNTIME_DIR/linuxqq-wayland-fix.log`） |
| `QQ_VOICE_LATENCY_MSEC` | 语音通话麦克风缓冲毫秒数（默认 `30`，设为 `0` 关闭） |
| `QQ_LINKCARD_FETCH` | 链接卡片抓取策略：`known`（默认）\| `all` \| `tencent` |
| `QQ_WAYLAND_FIX_ANGLE` | Wayland 下 ANGLE 后端：`auto` \| `vulkan` \| `swiftshader` \| `off` |
| `QQ_WAYLAND_FIX_VIDEO_PLAYER` | Wayland 下不兼容视频转交：`auto` \| `system` \| `qq` |

> 使用 Easy Effects 时，需在其输入与输出排除名单中同时添加 `TRAE`，否则 QQ 开启语音/屏幕共享时可能崩溃。

## 致谢

- 核心修复与注入框架均来自上游项目 **[SHORiN-KiWATA/linuxqq-wayland-fix](https://github.com/SHORiN-KiWATA/linuxqq-wayland-fix)**，非常感谢原作者的开源贡献。
- 亦致谢上游项目致谢列表中的 [littlekan233/qq-wayland-screenshare](https://github.com/littlekan233/qq-wayland-screenshare)、[xuwd1/wemeet-wayland-screenshare](https://github.com/xuwd1/wemeet-wayland-screenshare) 与 Linux 开源社区。

## 许可证

MIT。保留上游及 `protocol/` 下协议描述文件的原有版权声明。
