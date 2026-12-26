%global srcname linuxqq-fix

Name:           linuxqq-fix
Version:        %{_ver}
Release:        1%{?dist}
Summary:        Fix and enhance Linux QQ on both X11 and Wayland
License:        MIT
URL:            https://github.com/mistpip/%{srcname}
Source0:        %{name}-%{version}.tar.gz

BuildRequires:  gcc
BuildRequires:  make
BuildRequires:  pkgconfig(gio-unix-2.0)
BuildRequires:  pkgconfig(libpulse)
BuildRequires:  pkgconfig(libpipewire-0.3)
BuildRequires:  pkgconfig(x11)
BuildRequires:  pkgconfig(wayland-client)
BuildRequires:  wayland-devel
Requires:       glib2
Recommends:     linuxqq
Recommends:     xdg-desktop-portal
Conflicts:      linuxqq-wayland-fix
Obsoletes:      linuxqq-wayland-fix

%description
Auto-detects X11 and Wayland sessions for Linux QQ. Provides PTT voice
playback/sending, low-latency voice calls, flash transfer cards, image
previews, link preview cards, and Wayland screen sharing/clipboard/screenshot fixes.
Open "QQ（修复版）" from the application menu.

%prep
%autosetup

%build
%make_build PREFIX=%{_prefix} LIBEXECDIR=%{_libdir}/%{srcname} VERSION=%{version} \
    CFLAGS="%{optflags}" LDFLAGS="%{build_ldflags}"

%install
%make_install PREFIX=%{_prefix} LIBEXECDIR=%{_libdir}/%{srcname} VERSION=%{version}

%files
%license %{_datadir}/licenses/%{srcname}/LICENSE
%doc %{_docdir}/%{srcname}/README.md
%doc %{_docdir}/%{srcname}/docs
%{_bindir}/linuxqq-fix
%{_libdir}/%{srcname}/
%{_datadir}/applications/linuxqq-fix.desktop
%{_datadir}/applications/qq-screenshot-helper.desktop

%changelog
* Sat Dec 26 2026 mistpip - %{version}-1
- See https://github.com/mistpip/%{srcname}/releases
