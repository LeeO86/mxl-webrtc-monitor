# Third-party licences

What the container image ships beside the monitor itself (MIT, `LICENSE`). Written by
`docker/licenses.sh` while the image is built; each image has its own list in
`/usr/share/doc/mxl-webrtc-monitor/THIRD_PARTY_LICENSES.md`, and the texts beside it in `/usr/share/doc/`.

## Built from source

| Component | Version | Licence | Source | Texts in `/usr/share/doc/` |
| --- | --- | --- | --- | --- |
| MediaMTX (a program of its own; its Go modules are in its go.mod) | v1.20.1 | MIT | https://github.com/bluenviron/mediamtx | `mediamtx` |
| MXL | 218ddaa0a08c12ffe75fc475ae65aa3d9eef16d7 | Apache-2.0 | https://github.com/dmf-mxl/mxl | `mxl` |
| fmt (in MXL) | 12.2.1 | MIT | https://github.com/fmtlib/fmt | `fmt` |
| spdlog (in MXL) | 1.17.0 | MIT | https://github.com/gabime/spdlog | `spdlog` |
| stduuid (in MXL) | 1.2.3 | MIT | https://github.com/mariusbancila/stduuid | `stduuid` |
| Microsoft GSL (in MXL) | 4.2.2 | MIT | https://github.com/microsoft/GSL | `ms-gsl` |
| libuuid (in MXL) | 1.0.3 | BSD-3-Clause | https://sourceforge.net/projects/libuuid/ | `libuuid` |
| picojson (in MXL and in the monitor) | 1.3.0 | BSD-2-Clause | https://github.com/kazuho/picojson | `picojson` |
| nmos-cpp, with the AMWA NMOS JSON schemas | fe303849527394b03bdedc8f161f377fe458bb62 | Apache-2.0 | https://github.com/sony/nmos-cpp | `nmos-cpp` |
| jwt-cpp (in nmos-cpp) | as in nmos-cpp | MIT | https://github.com/Thalhammer/jwt-cpp | `jwt-cpp` |
| JSON schema validator (in nmos-cpp) | as in nmos-cpp | MIT | https://github.com/pboettch/json-schema-validator | `json-schema-validator` |
| JSON for Modern C++ (in nmos-cpp) | 3.11.3-1 | MIT | https://github.com/nlohmann/json | `nlohmann-json` |
| WebSocket++ (in nmos-cpp) | 0.8.2-4 | BSD-3-Clause | https://github.com/zaphoyd/websocketpp | `websocketpp` |
| Boost headers (in nmos-cpp) | 1.83.0-2.1ubuntu3.3 | BSL-1.0 | https://www.boost.org | `boost` |
| Vue (in the web UI) | 3.5.43 | MIT | https://github.com/vuejs/core | `vue` |
| hls.js (in the web UI) | 1.7.3 | Apache-2.0 | https://github.com/video-dev/hls.js | `hls.js` |
| mxl-webrtc-monitor | 1.5.0 | MIT | https://github.com/LeeO86/mxl-webrtc-monitor | `mxl-webrtc-monitor` |

The monitor encodes with x264 (GPL-2.0-or-later) and loads FFmpeg through GStreamer; Ubuntu builds FFmpeg
with its GPL parts. Both, and GStreamer (LGPL-2.1-or-later), are in the package list below.

## Ubuntu packages

The licence texts are in `/usr/share/doc/<package>/copyright`, the sources on https://packages.ubuntu.com.

| Package | Version | Source package | Licences named in its copyright file |
| --- | --- | --- | --- |
| adduser | 3.137ubuntu1 | adduser | GPL-2+ |
| adwaita-icon-theme | 46.0-1 | adwaita-icon-theme | CC-BY-3.0-US; CC-BY-SA-2.0-IT; CC-BY-SA-3.0 or LGPL-3, and CC-BY-SA-4.0; CC-BY-SA-3.0-US; CC-BY-SA-3.0-US or LGPL-3; CC-BY-SA-3.0-Unported; CC-BY-SA-4.0; GFDL-1.2+; GFDL-1.2+ or CC-BY-SA-3.0-Unported or CC-BY-SA-2.0-IT, and CC-BY-3.0-US; GPL-2; GPL-3+; GPL-unspecified |
| apt | 2.8.3 | apt | BSD-3-clause; Expat; GPL-2; GPL-2+ |
| at-spi2-common | 2.52.0-1build1 | at-spi2-core | AFL-2.1; AFL-2.1 or GPL-2+; GPL-2; GPL-2+; LGPL-2+; LGPL-2.1+; public-domain |
| base-files | 13ubuntu10.5 | base-files | see the file |
| base-passwd | 3.6.3build1 | base-passwd | GPL-2; public-domain |
| bash | 5.2.21-2ubuntu4 | bash | BSD-4-clause-UC; BSD-4-clause-UC and MIT-like; GFDL-NIV-1.3; GPL-2+; GPL-3+; GPL-3+ with Bison exception; Latex2e; MIT-like; permissive |
| bsdutils | 1:2.39.3-9ubuntu6.6 | util-linux | BSD-3-clause; BSD-4-clause; BSLA; GPL-2; GPL-2+; GPL-3+; LGPL; LGPL-2+; LGPL-2.1+; LGPL-3+; MIT; public-domain |
| ca-certificates | 20261130ubuntu0.24.04.1 | ca-certificates | GPL-2+; MPL-2.0 |
| coreutils | 9.4-3ubuntu6.3 | coreutils | BSD-4-clause-UC; FSFULLR; GFDL-NIV-1.3; GPL-3+; GPL-3+ and BSD-4-clause-UC; GPL-3+ and ISC; ISC |
| curl | 8.5.0-2ubuntu10.16 | curl | BSD-3-Clause; BSD-3-clause; BSD-4-Clause-UC; FSFULLR; GPL-2+ with Autoconf-data exception; GPL-2+ with Libtool exception; GPL-3+ with Autoconf-data exception; ISC; OLDAP-2.8; X11; curl |
| dash | 0.5.12-6ubuntu5 | dash | BSD-3-Clause; BSD-3-clause; GPL-2+; public-domain |
| dbus | 1.14.10-4ubuntu4.1 | dbus | AFL-2.1; BSD-3-clause; BSD-3-clause and BSD-3-clause-generic; BSD-3-clause-generic; Expat; FSF-unlimited-permission; GPL-2+; GPL-2+ or AFL-2.1, and Expat and Tcl-BSDish; LGPL-2.1+; Tcl-BSDish; autoconf-archive-permissive; g10-permissive |
| dbus-bin | 1.14.10-4ubuntu4.1 | dbus | AFL-2.1; BSD-3-clause; BSD-3-clause and BSD-3-clause-generic; BSD-3-clause-generic; Expat; FSF-unlimited-permission; GPL-2+; GPL-2+ or AFL-2.1, and Expat and Tcl-BSDish; LGPL-2.1+; Tcl-BSDish; autoconf-archive-permissive; g10-permissive |
| dbus-daemon | 1.14.10-4ubuntu4.1 | dbus | AFL-2.1; BSD-3-clause; BSD-3-clause and BSD-3-clause-generic; BSD-3-clause-generic; Expat; FSF-unlimited-permission; GPL-2+; GPL-2+ or AFL-2.1, and Expat and Tcl-BSDish; LGPL-2.1+; Tcl-BSDish; autoconf-archive-permissive; g10-permissive |
| dbus-session-bus-common | 1.14.10-4ubuntu4.1 | dbus | AFL-2.1; BSD-3-clause; BSD-3-clause and BSD-3-clause-generic; BSD-3-clause-generic; Expat; FSF-unlimited-permission; GPL-2+; GPL-2+ or AFL-2.1, and Expat and Tcl-BSDish; LGPL-2.1+; Tcl-BSDish; autoconf-archive-permissive; g10-permissive |
| dbus-system-bus-common | 1.14.10-4ubuntu4.1 | dbus | AFL-2.1; BSD-3-clause; BSD-3-clause and BSD-3-clause-generic; BSD-3-clause-generic; Expat; FSF-unlimited-permission; GPL-2+; GPL-2+ or AFL-2.1, and Expat and Tcl-BSDish; LGPL-2.1+; Tcl-BSDish; autoconf-archive-permissive; g10-permissive |
| dbus-user-session | 1.14.10-4ubuntu4.1 | dbus | AFL-2.1; BSD-3-clause; BSD-3-clause and BSD-3-clause-generic; BSD-3-clause-generic; Expat; FSF-unlimited-permission; GPL-2+; GPL-2+ or AFL-2.1, and Expat and Tcl-BSDish; LGPL-2.1+; Tcl-BSDish; autoconf-archive-permissive; g10-permissive |
| dconf-gsettings-backend | 0.40.0-4ubuntu0.1 | dconf | GPL-3; LGPL-2+ |
| dconf-service | 0.40.0-4ubuntu0.1 | dconf | GPL-3; LGPL-2+ |
| debconf | 1.5.86ubuntu1 | debconf | BSD-2-clause |
| debianutils | 5.17build1 | debianutils | GPL-2+; SMAIL-GPL; public-domain |
| diffutils | 1:3.10-1ubuntu0.1 | diffutils | FSFAP; FSFULLR; GFDL-NIV-1.3; GPL-2+; GPL-3+; GPL-3+ and FSFULLR; GPL-3+ with autoconf exception; GPL-3+ with texinfo exception; LGPL-2.0+; LGPL-2.1+; LGPL-3.0+; LGPL-3.0+ or GPL-2+; X11; public-domain |
| dpkg | 1.22.6ubuntu6.6 | dpkg | GPL-2+; public-domain-s-s-d |
| e2fsprogs | 1.47.0-2.4~exp1ubuntu4.1 | e2fsprogs | Apache-2; BSD-3-Clause; GPL or MIT-US-export; GPL-2; GPL-2+ with Texinfo exception; ISC; Kazlib; LGPL-2; Latex2e |
| findutils | 4.9.0-5build1 | findutils | BSD-3-clause; BSD-3-clause and/or GPL-3+; FSFAP; FSFULLR; GFDL-NIV-1.3+; GPL with automake exception; GPL-2+; GPL-2+ with Autoconf-data exception; GPL-3+; GPL-3+ with Autoconf-data exception; GPL-3+ with Bison-2.2 exception; ISC; ISC and/or LGPL-2.1+; LGPL-2+; LGPL-2.1+; LGPL-3; LGPL-3+; X11; public-domain |
| fontconfig | 2.15.0-1.1ubuntu2 | fontconfig | see the file |
| fontconfig-config | 2.15.0-1.1ubuntu2 | fontconfig | see the file |
| fonts-dejavu-core | 2.37-8 | fonts-dejavu | GPL-2+; bitstream-vera |
| fonts-dejavu-mono | 2.37-8 | fonts-dejavu | GPL-2+; bitstream-vera |
| gcc-14-base | 14.2.0-4ubuntu2~24.04.1 | gcc-14 | see the file |
| glib-networking | 2.80.0-1build1 | glib-networking | LGPL-2+; LGPL-2+ and LGPL-2.1+; LGPL-2.1+ |
| glib-networking-common | 2.80.0-1build1 | glib-networking | LGPL-2+; LGPL-2+ and LGPL-2.1+; LGPL-2.1+ |
| glib-networking-services | 2.80.0-1build1 | glib-networking | LGPL-2+; LGPL-2+ and LGPL-2.1+; LGPL-2.1+ |
| gpgv | 2.4.4-2ubuntu17.6 | gnupg2 | BSD-3-clause; CC0-1.0; Expat; GPL-2+; GPL-3+; GPL-3+ or BSD-3-clause; LGPL-2.1+; LGPL-3+; LGPL-3+ or GPL-2+; RFC-Reference; TinySCHEME; permissive |
| grep | 3.11-4build1 | grep | GPL-3+ |
| gsettings-desktop-schemas | 46.1-0ubuntu1 | gsettings-desktop-schemas | LGPL-2.1+ |
| gstreamer1.0-libav | 1.24.1-1build1 | gst-libav1.0 | LGPL-2+; LGPL-2.1+ |
| gstreamer1.0-plugins-bad | 1.24.2-1ubuntu4 | gst-plugins-bad1.0 | BSD (2 clause); BSD (3 clause); GPL-2+; GPL-3+; LGPL; LGPL-2+; LGPL-2.1+; LGPL-2.1,; MIT/X11 (BSD like); MIT/X11 (BSD like) LGPL-2+; MPL-1.1; MPL-1.1 GPL; MPL-1.1 GPL GPL-2+ LGPL (v2 or later) (with incorrect FSF address); MPL-1.1 LGPL-2+; UNKNOWN |
| gstreamer1.0-plugins-base | 1.24.2-1ubuntu0.7 | gst-plugins-base1.0 | BSD (2 clause); BSD (3 clause); GPL-2+; LGPL-2+; MIT/X11 (BSD like) LGPL-2+ |
| gstreamer1.0-plugins-good | 1.24.2-1ubuntu1.10 | gst-plugins-good1.0 | BSD; BSD (3 clause); GPL-2+; LGPL; LGPL-2; LGPL-2+; LGPL-2.1+; MIT/X11 (BSD like) LGPL-2+ |
| gstreamer1.0-plugins-ugly | 1.24.1-1build1 | gst-plugins-ugly1.0 | GPL-2+; LGPL-2+; LGPL-2.1+; MIT/X11 (BSD like) LGPL-2+ |
| gstreamer1.0-rtsp | 1.24.2-1 | gst-rtsp-server1.0 | LGPL-2+ |
| gstreamer1.0-tools | 1.24.2-1ubuntu0.2 | gstreamer1.0 | GPL-2+; GPL-3+; LGPL-2+; LGPL-2.1+ |
| gstreamer1.0-x | 1.24.2-1ubuntu0.7 | gst-plugins-base1.0 | BSD (2 clause); BSD (3 clause); GPL-2+; LGPL-2+; MIT/X11 (BSD like) LGPL-2+ |
| gtk-update-icon-cache | 3.24.41-4ubuntu1.3 | gtk+3.0 | Apache-2.0; CC-BY-SA-4.0; Expat; GPL-3+; LGPL-2+; LGPL-2+ and LGPL-2.1+ and Expat; LGPL-2+ and ZPL-2.1; LGPL-2+ or SWL; LGPL-2.1+; SWL; X11R5-permissive; ZPL-2.1; check-gdk-cairo-permissive; other; unencumbered |
| gzip | 1.12-1ubuntu3.2 | gzip | FSF-manpages; GFDL-1.3+-no-invariant; GPL-3+ |
| hicolor-icon-theme | 0.17-2 | hicolor-icon-theme | GPL-2+ |
| hostname | 3.23+nmu2ubuntu2 | hostname | GPL-2 |
| humanity-icon-theme | 0.6.16 | humanity-icon-theme | see the file |
| init-system-helpers | 1.66ubuntu1 | init-system-helpers | BSD-3-clause; GPL-2+ |
| iso-codes | 4.16.0-1 | iso-codes | LGPL-2.1+ |
| liba52-0.7.4 | 0.7.4-20build1 | a52dec | GPL-2+ |
| libaa1 | 1.4p5-51.1 | aalib | Abstyles; Custom; LGPL-2.0+ |
| libacl1 | 2.3.2-1build1.1 | acl | GPL-2+; LGPL-2+ |
| libaom3 | 3.8.2-2ubuntu0.2 | aom | BSD-2-Clause; BSD-2-clause; BSD-3-clause; Expat; ISC; public-domain-md5 |
| libapparmor1 | 4.0.1really4.0.1-0ubuntu0.24.04.9 | apparmor | BSD-3-clause; BSD-3-clause or GPL-2+; GPL-2; GPL-2+; LGPL-2.1+ |
| libapt-pkg6.0t64 | 2.8.3 | apt | BSD-3-clause; Expat; GPL-2; GPL-2+ |
| libargon2-1 | 0~20190702+dfsg-4build1 | argon2 | Apache-2.0; CC0; CC0 or Apache-2.0 |
| libasound2-data | 1.2.11-1ubuntu0.5 | alsa-lib | LPGL-2.1+ |
| libasound2t64 | 1.2.11-1ubuntu0.5 | alsa-lib | LPGL-2.1+ |
| libass9 | 1:0.17.1-2build1 | libass | GPL-2+; ISC; NTP; Unlicense |
| libassuan0 | 2.5.6-1build1 | libassuan | GAP; GAP~FSF; GPL-2+; GPL-2+ with libtool exception; GPL-3+; LGPL-2.1+; LGPL-3+ |
| libasyncns0 | 0.8-6build4 | libasyncns | LGPL-2.1+ |
| libatk-bridge2.0-0t64 | 2.52.0-1build1 | at-spi2-core | AFL-2.1; AFL-2.1 or GPL-2+; GPL-2; GPL-2+; LGPL-2+; LGPL-2.1+; public-domain |
| libatk1.0-0t64 | 2.52.0-1build1 | at-spi2-core | AFL-2.1; AFL-2.1 or GPL-2+; GPL-2; GPL-2+; LGPL-2+; LGPL-2.1+; public-domain |
| libatspi2.0-0t64 | 2.52.0-1build1 | at-spi2-core | AFL-2.1; AFL-2.1 or GPL-2+; GPL-2; GPL-2+; LGPL-2+; LGPL-2.1+; public-domain |
| libattr1 | 1:2.5.2-1ubuntu0.1 | attr | GPL-2+; LGPL-2+ |
| libaudit-common | 1:3.1.2-2.1build1.1 | audit | GPL-2; LGPL-2.1 |
| libaudit1 | 1:3.1.2-2.1build1.1 | audit | GPL-2; LGPL-2.1 |
| libavahi-client3 | 0.8-13ubuntu6.2 | avahi | see the file |
| libavahi-common-data | 0.8-13ubuntu6.2 | avahi | see the file |
| libavahi-common3 | 0.8-13ubuntu6.2 | avahi | see the file |
| libavahi-compat-libdnssd1 | 0.8-13ubuntu6.2 | avahi | see the file |
| libavc1394-0 | 0.5.4-5build3 | libavc1394 | GPL-2+; LGPL-2.1+ |
| libavcodec60 | 7:6.1.1-3ubuntu5 | ffmpeg | BSD-1-clause; BSD-2-clause; BSD-3-clause; BSL; Expat; GPL-2+; GPL-3+; IJG; ISC; LGPL-2+; LGPL-2.1+; LGPL-2.1+ and BSD-2-clause; LGPL-2.1+ and BSD-3-clause; LGPL-2.1+ and BSL; LGPL-2.1+ and Expat; LGPL-2.1+ and Sundry; Sundry; Zlib; man-page; public-domain |
| libavfilter9 | 7:6.1.1-3ubuntu5 | ffmpeg | BSD-1-clause; BSD-2-clause; BSD-3-clause; BSL; Expat; GPL-2+; GPL-3+; IJG; ISC; LGPL-2+; LGPL-2.1+; LGPL-2.1+ and BSD-2-clause; LGPL-2.1+ and BSD-3-clause; LGPL-2.1+ and BSL; LGPL-2.1+ and Expat; LGPL-2.1+ and Sundry; Sundry; Zlib; man-page; public-domain |
| libavformat60 | 7:6.1.1-3ubuntu5 | ffmpeg | BSD-1-clause; BSD-2-clause; BSD-3-clause; BSL; Expat; GPL-2+; GPL-3+; IJG; ISC; LGPL-2+; LGPL-2.1+; LGPL-2.1+ and BSD-2-clause; LGPL-2.1+ and BSD-3-clause; LGPL-2.1+ and BSL; LGPL-2.1+ and Expat; LGPL-2.1+ and Sundry; Sundry; Zlib; man-page; public-domain |
| libavtp0 | 0.2.0-1build1 | libavtp | BSD-3-clause |
| libavutil58 | 7:6.1.1-3ubuntu5 | ffmpeg | BSD-1-clause; BSD-2-clause; BSD-3-clause; BSL; Expat; GPL-2+; GPL-3+; IJG; ISC; LGPL-2+; LGPL-2.1+; LGPL-2.1+ and BSD-2-clause; LGPL-2.1+ and BSD-3-clause; LGPL-2.1+ and BSL; LGPL-2.1+ and Expat; LGPL-2.1+ and Sundry; Sundry; Zlib; man-page; public-domain |
| libblas3 | 3.12.0-3build1.1 | lapack | BSD-3-clause; BSD-3-clause-intel |
| libblkid1 | 2.39.3-9ubuntu6.6 | util-linux | BSD-3-clause; BSD-4-clause; BSLA; GPL-2; GPL-2+; GPL-3+; LGPL; LGPL-2+; LGPL-2.1+; LGPL-3+; MIT; public-domain |
| libbluray2 | 1:1.3.4-1build1 | libbluray | BSD-3-clause; GPL-2+; LGPL-2.1+; MPL-1.0; MPL-1.0 or GPL-2+ or LGPL-2.1+; custom |
| libboost-chrono1.83.0t64 | 1.83.0-2.1ubuntu3.2 | boost1.83 | Apache-2.0; Apache-2.0 and BSL-1.0; BSD2; BSD2 and BSL-1.0; BSD3_DEShaw; BSD3_DEShaw and BSL-1.0; BSD3_Google; BSL-1.0; BSL-1.0 and CrystalClear; BSL-1.0 and HP and SGI; BSL-1.0 and Jam; BSL-1.0 and Kempf; BSL-1.0 and MIT; BSL-1.0 and NIST; BSL-1.0 and OldBoost1; BSL-1.0 and OldBoost2; BSL-1.0 and Python; BSL-1.0 and SGI; BSL-1.0 and Zlib; Caramel; CrystalClear; HP; Jam; Kempf; MIT; NIST; OldBoost1; OldBoost2; OldBoost3; Python; SGI; Spencer; Zlib |
| libboost-thread1.83.0 | 1.83.0-2.1ubuntu3.2 | boost1.83 | Apache-2.0; Apache-2.0 and BSL-1.0; BSD2; BSD2 and BSL-1.0; BSD3_DEShaw; BSD3_DEShaw and BSL-1.0; BSD3_Google; BSL-1.0; BSL-1.0 and CrystalClear; BSL-1.0 and HP and SGI; BSL-1.0 and Jam; BSL-1.0 and Kempf; BSL-1.0 and MIT; BSL-1.0 and NIST; BSL-1.0 and OldBoost1; BSL-1.0 and OldBoost2; BSL-1.0 and Python; BSL-1.0 and SGI; BSL-1.0 and Zlib; Caramel; CrystalClear; HP; Jam; Kempf; MIT; NIST; OldBoost1; OldBoost2; OldBoost3; Python; SGI; Spencer; Zlib |
| libbrotli1 | 1.1.0-2ubuntu0.1 | brotli | MIT |
| libbs2b0 | 3.1.0+dfsg-7build1 | libbs2b | Expat; FSF-unlimited; GPL-2+; GPL-3+; MIT+FSF-public |
| libbsd0 | 0.12.1-1build1.1 | libbsd | BSD-2-clause; BSD-2-clause-NetBSD; BSD-2-clause-author; BSD-2-clause-verbatim; BSD-3-clause; BSD-3-clause-John-Birrell; BSD-3-clause-Regents; BSD-3-clause-Regents and BSD-2-clause-NetBSD; BSD-3-clause-author; BSD-5-clause-Peter-Wemm; Beerware; Expat; ISC; ISC-Original; public-domain |
| libbz2-1.0 | 1.0.8-5.1ubuntu0.1 | bzip2 | BSD-variant; GPL-2 |
| libc-bin | 2.39-0ubuntu8.9 | glibc | see the file |
| libc6 | 2.39-0ubuntu8.9 | glibc | see the file |
| libcaca0 | 0.99.beta20-4ubuntu0.2 | libcaca | GPL; GPL-2+; ISC; LGPL-2+; WTFPL-2 |
| libcairo-gobject2 | 1.18.0-3build1 | cairo | see the file |
| libcairo2 | 1.18.0-3build1 | cairo | see the file |
| libcap-ng0 | 0.8.4-2build2 | libcap-ng | GPL-2+; GPL-3; LGPL-2.1+ |
| libcap2 | 1:2.66-5ubuntu2.4 | libcap2 | BSD-3-clause; BSD-3-clause or GPL-2; BSD-3-clause or GPL-2+; GPL-2; GPL-2+ |
| libcap2-bin | 1:2.66-5ubuntu2.4 | libcap2 | BSD-3-clause; BSD-3-clause or GPL-2; BSD-3-clause or GPL-2+; GPL-2; GPL-2+ |
| libcdio19t64 | 2.1.0-4.1ubuntu1.2 | libcdio | GFDL-1.2; GPL-2+ with autoconf-macro exception; GPL-3; GPL-3 and GFDL-1.2 |
| libcdparanoia0 | 3.10.2+debian-14build3 | cdparanoia | GPL-2+; LGPL-2.1+ |
| libchromaprint1 | 1.5.1-5 | chromaprint | BSD-3-clause; Expat; LGPL-2.1+ |
| libcjson1 | 1.7.17-1 | cjson | Apache-2.0; MIT |
| libcodec2-1.2 | 1.2.0-2build1 | codec2 | JMVBSD; KISSFFTBSD; LGPL-2.1 |
| libcolord2 | 1.4.7-1build2 | colord | CC0-1.0; CC0-1.0 and NPES; GFDL-NIV; GPL-2+; LGPL-2.1+; NPES |
| libcom-err2 | 1.47.0-2.4~exp1ubuntu4.1 | e2fsprogs | Apache-2; BSD-3-Clause; GPL or MIT-US-export; GPL-2; GPL-2+ with Texinfo exception; ISC; Kazlib; LGPL-2; Latex2e |
| libcpprest2.10 | 2.10.19-2build2 | cpprest | Expat; Ms-PL |
| libcrypt1 | 1:4.4.36-4build1 | libxcrypt | see the file |
| libcryptsetup12 | 2:2.7.0-1ubuntu4.2 | cryptsetup | Apache-2.0; CC0; CC0 or Apache-2.0; GPL-2+; GPL-2+ with OpenSSL exception; GPL-3+; LGPL-2.1+; LGPL-2.1+ with OpenSSL exception; public-domain |
| libcups2t64 | 2.4.7-1.2ubuntu7.14 | cups | Apache-2.0; Apache-2.0-with-GPL2-LGPL2-Exception; Apache-2.0-with-GPL2-LGPL2-Exception or BSD-2-clause; BSD-2-Clause; FSFUL; Zlib |
| libcurl3t64-gnutls | 8.5.0-2ubuntu10.16 | curl | BSD-3-Clause; BSD-3-clause; BSD-4-Clause-UC; FSFULLR; GPL-2+ with Autoconf-data exception; GPL-2+ with Libtool exception; GPL-3+ with Autoconf-data exception; ISC; OLDAP-2.8; X11; curl |
| libcurl4t64 | 8.5.0-2ubuntu10.16 | curl | BSD-3-Clause; BSD-3-clause; BSD-4-Clause-UC; FSFULLR; GPL-2+ with Autoconf-data exception; GPL-2+ with Libtool exception; GPL-3+ with Autoconf-data exception; ISC; OLDAP-2.8; X11; curl |
| libdatrie1 | 0.2.13-3build1 | libdatrie | GPL-2+; LGPL-2.1+ |
| libdav1d7 | 1.4.1-1build1 | dav1d | BSD-2-clause; ISC; ISC and BSD-2-clause; public-domain |
| libdb5.3t64 | 5.3.28+dfsg2-7 | db5.3 | Artistic or BSD-3-clause; BSD-3-clause; BSD-3-clause-fjord; GPL; GPL or Artistic; GPL-3; MIT-old; Ms-PL; Sleepycat; Sleepycat and BSD-3-clause; TCL-like; X11; zlib |
| libdbus-1-3 | 1.14.10-4ubuntu4.1 | dbus | AFL-2.1; BSD-3-clause; BSD-3-clause and BSD-3-clause-generic; BSD-3-clause-generic; Expat; FSF-unlimited-permission; GPL-2+; GPL-2+ or AFL-2.1, and Expat and Tcl-BSDish; LGPL-2.1+; Tcl-BSDish; autoconf-archive-permissive; g10-permissive |
| libdc1394-25 | 2.2.6-4build1 | libdc1394 | see the file |
| libdca0 | 0.0.7-2build1 | libdca | GPL-2+; LGPL-2+ |
| libdconf1 | 0.40.0-4ubuntu0.1 | dconf | GPL-3; LGPL-2+ |
| libde265-0 | 1.0.15-1ubuntu0.2 | libde265 | BSD-4-clause; GPL-3+; LGPL-3+; other-1; public-domain-1 |
| libdebconfclient0 | 0.271ubuntu3 | cdebconf | BSD-2-Clause; BSD-2-clause; GPL-2+ |
| libdecor-0-0 | 0.2.2-1build2 | libdecor-0 | Expat; GPL-3.0+ |
| libdeflate0 | 1.19-1build1.1 | libdeflate | Expat |
| libdevmapper1.02.1 | 2:1.02.185-3ubuntu3.2 | lvm2 | BSD-2-Clause; GPL-2.0; GPL-2.0+; LGPL-2.1 |
| libdirectfb-1.7-7t64 | 1.7.7-11.1ubuntu2 | directfb | Apache-2.0; BSD-3-clause; BSD-3-clause or GPL-2+; Expat; GPL-2; GPL-2 and Expat; GPL-2+; LGPL-2.0+; LGPL-2.0+ and Expat; LGPL-2.1+ |
| libdrm-amdgpu1 | 2.4.125-1ubuntu0.1~24.04.2 | libdrm | see the file |
| libdrm-common | 2.4.125-1ubuntu0.1~24.04.2 | libdrm | see the file |
| libdrm-intel1 | 2.4.125-1ubuntu0.1~24.04.2 | libdrm | see the file |
| libdrm2 | 2.4.125-1ubuntu0.1~24.04.2 | libdrm | see the file |
| libduktape207 | 2.7.0+tests-0ubuntu3 | duktape | CC0; expat; unicode |
| libdv4t64 | 1.0.0-17.1build1 | libdv | GPL-2+; LGPL-2.1+ |
| libdvdnav4 | 6.1.1-3build1 | libdvdnav | GPL-2+; LGPL-2+ |
| libdvdread8t64 | 6.1.3-1.1build1 | libdvdread | GPL-2; GPL-2 or GPL-3; GPL-2+; GPL-3; LGPL-2.1+ |
| libdw1t64 | 0.190-1.1ubuntu0.2 | elfutils | BSD-2-clause; GFDL-NIV-1.3; GPL-3+; GPL-3+ with Bison exception; LGPL-2.1+; LGPL-3+ or GPL-2+ |
| libedit2 | 3.1-20230828-1build1 | libedit | BSD-3-clause |
| libegl-mesa0 | 25.2.8-0ubuntu0.24.04.5 | mesa | (MIT OR Apache-2.0) AND Unicode-DFS-2016; Apache-2.0; Apache-2.0 OR MIT; BSD-2-clause; BSD-3-google; BSL; GPL; GPL-1+; GPL-2; GPL-2 or MIT; Khronos; MIT; MIT OR Apache-2.0; MLAA; SGI; Unicode-DFS-2016 |
| libegl1 | 1.7.0-1build1 | libglvnd | 	Apache-2.0; 	BSD-1-clause; 	GPL; 	GPL-3+; 	MIT; 	public-domain; Apache-2.0; BSD-1-clause; GPL; GPL-3+; MIT |
| libelf1t64 | 0.190-1.1ubuntu0.2 | elfutils | BSD-2-clause; GFDL-NIV-1.3; GPL-3+; GPL-3+ with Bison exception; LGPL-2.1+; LGPL-3+ or GPL-2+ |
| libepoxy0 | 1.5.10-1build1 | libepoxy | Expat |
| libexpat1 | 2.6.1-2ubuntu0.8 | expat | MIT |
| libext2fs2t64 | 1.47.0-2.4~exp1ubuntu4.1 | e2fsprogs | Apache-2; BSD-3-Clause; GPL or MIT-US-export; GPL-2; GPL-2+ with Texinfo exception; ISC; Kazlib; LGPL-2; Latex2e |
| libfaad2 | 2.11.1-1build1 | faad2 | GPL-2+; GPL-3+ |
| libfdisk1 | 2.39.3-9ubuntu6.6 | util-linux | BSD-3-clause; BSD-4-clause; BSLA; GPL-2; GPL-2+; GPL-3+; LGPL; LGPL-2+; LGPL-2.1+; LGPL-3+; MIT; public-domain |
| libffi8 | 3.4.6-1build1 | libffi | Expat; GPL; GPL-2+; GPL-3+; MPL-1.1 or GPL-2+ or LGPL-2.1+; X11; public-domain |
| libfftw3-double3 | 3.3.10-1ubuntu3 | fftw3 | GPL-2+ |
| libflac12t64 | 1.4.3+ds-2.1ubuntu2 | flac | BSD-3-clause; GFDL-1.1+; GPL-2+; GPL-2+ or LGPL-2.1+; ISC; LGPL-2+; LGPL-2.1+; Public-domain |
| libflite1 | 2.2-6build3 | flite | see the file |
| libfluidsynth3 | 2.3.4-1build3 | fluidsynth | CC-BY-SA-3.0; LGPL-2+; LGPL-2.1+; MIT/X11; Public-domain |
| libfontconfig1 | 2.15.0-1.1ubuntu2 | fontconfig | see the file |
| libfreeaptx0 | 0.1.1-2build1 | libfreeaptx | GPL-2+; LGPL-2.1+ |
| libfreetype6 | 2.13.2+dfsg-1ubuntu0.2 | freetype | BSD-3-Clause; BSL-1.0; Expat; FSFAP; FTL; FTL and Expat; GPL-2+; GPL-3+; MIT-Modern-Variant; MIT-SMC; OpenGroup-MIT; Public-Domain; Zlib |
| libfribidi0 | 1.0.13-3build1 | fribidi | LGPL-2.1+ |
| libgbm1 | 25.2.8-0ubuntu0.24.04.5 | mesa | (MIT OR Apache-2.0) AND Unicode-DFS-2016; Apache-2.0; Apache-2.0 OR MIT; BSD-2-clause; BSD-3-google; BSL; GPL; GPL-1+; GPL-2; GPL-2 or MIT; Khronos; MIT; MIT OR Apache-2.0; MLAA; SGI; Unicode-DFS-2016 |
| libgcc-s1 | 14.2.0-4ubuntu2~24.04.1 | gcc-14 | see the file |
| libgcrypt20 | 1.10.3-2ubuntu0.2 | libgcrypt20 | see the file |
| libgdk-pixbuf-2.0-0 | 2.42.10+dfsg-3ubuntu3.3 | gdk-pixbuf | CC0-1.0; GPL-2+; LGPL-2+; LGPL-2+ and LGPL-2.1+ and CC0-1.0; LGPL-2.1+ |
| libgdk-pixbuf2.0-common | 2.42.10+dfsg-3ubuntu3.3 | gdk-pixbuf | CC0-1.0; GPL-2+; LGPL-2+; LGPL-2+ and LGPL-2.1+ and CC0-1.0; LGPL-2.1+ |
| libgfortran5 | 14.2.0-4ubuntu2~24.04.1 | gcc-14 | see the file |
| libgl1 | 1.7.0-1build1 | libglvnd | 	Apache-2.0; 	BSD-1-clause; 	GPL; 	GPL-3+; 	MIT; 	public-domain; Apache-2.0; BSD-1-clause; GPL; GPL-3+; MIT |
| libgl1-mesa-dri | 25.2.8-0ubuntu0.24.04.5 | mesa | (MIT OR Apache-2.0) AND Unicode-DFS-2016; Apache-2.0; Apache-2.0 OR MIT; BSD-2-clause; BSD-3-google; BSL; GPL; GPL-1+; GPL-2; GPL-2 or MIT; Khronos; MIT; MIT OR Apache-2.0; MLAA; SGI; Unicode-DFS-2016 |
| libgles2 | 1.7.0-1build1 | libglvnd | 	Apache-2.0; 	BSD-1-clause; 	GPL; 	GPL-3+; 	MIT; 	public-domain; Apache-2.0; BSD-1-clause; GPL; GPL-3+; MIT |
| libglib2.0-0t64 | 2.80.0-6ubuntu3.10 | glib2.0 | AFL-2.0; AFL-2.0 or LGPL-2.1+; Apache-2.0 with LLVM exception; CC-BY-SA-3.0; CC0-1.0; CC0-1.0 or Mingw-PD; Expat; FSFULLR; GPL-2+; Iconv-PD; Janik-permissive; Janik-permissive and old-glib-tests; Kuchling-PD; LGPL-2+; LGPL-2.1+; LGPL-2.1+ and Kuchling-PD and Plumb-PD; LGPL-3+; Mingw-PD; Plumb-PD; Unicode-DFS-2016; bzip2-1.0.6; cmph; old-glib-tests |
| libglvnd0 | 1.7.0-1build1 | libglvnd | 	Apache-2.0; 	BSD-1-clause; 	GPL; 	GPL-3+; 	MIT; 	public-domain; Apache-2.0; BSD-1-clause; GPL; GPL-3+; MIT |
| libglx-mesa0 | 25.2.8-0ubuntu0.24.04.5 | mesa | (MIT OR Apache-2.0) AND Unicode-DFS-2016; Apache-2.0; Apache-2.0 OR MIT; BSD-2-clause; BSD-3-google; BSL; GPL; GPL-1+; GPL-2; GPL-2 or MIT; Khronos; MIT; MIT OR Apache-2.0; MLAA; SGI; Unicode-DFS-2016 |
| libglx0 | 1.7.0-1build1 | libglvnd | 	Apache-2.0; 	BSD-1-clause; 	GPL; 	GPL-3+; 	MIT; 	public-domain; Apache-2.0; BSD-1-clause; GPL; GPL-3+; MIT |
| libgme0 | 0.6.3-7build1 | game-music-emu | LGPL-2.1+; MIT |
| libgmp10 | 2:6.3.0+dfsg-2ubuntu6.1 | gmp | GPL-2+; GPL-2+ or LGPL-3+; GPL-3+; GPL-3+ with Bison exception; LGPL-3+ |
| libgnutls30t64 | 3.8.3-1.1ubuntu3.6 | gnutls28 | Apache-2.0; BSD-3-Clause; CC0 license; Expat; GPLv3+; LGPLv2.1+; LGPLv3+_or_GPLv2+; The main library is licensed under GNU Lesser |
| libgomp1 | 14.2.0-4ubuntu2~24.04.1 | gcc-14 | see the file |
| libgpg-error0 | 1.47-3build2.1 | libgpg-error | BSD-3-clause; GPL-3+; LGPL-2.1+; LGPL-2.1+ or BSD-3-clause; g10-permissive |
| libgpm2 | 1.20.7-11 | gpm | GPL-2.0+; GPL-3.0+ |
| libgraphite2-3 | 1.3.14-2ubuntu0.24.04.1 | graphite2 | Artistic; Artistic or GPL-1+; GPL-1+; GPL-2+; LGPL-2.1+; LGPL-2.1+ or GPL-2+ or MPL-1.1; LGPL-2.1+ or MPL-1.1 or GPL-2+; MPL-1.1; custom-sil-open-font-license; public-domain |
| libgsm1 | 1.0.22-1build1 | libgsm | TU-Berlin-2.0 |
| libgssapi-krb5-2 | 1.20.1-6ubuntu2.12 | krb5 | see the file |
| libgssdp-1.6-0 | 1.6.3-1build3 | gssdp | LGPL-2.1+ |
| libgstreamer-gl1.0-0 | 1.24.2-1ubuntu0.7 | gst-plugins-base1.0 | BSD (2 clause); BSD (3 clause); GPL-2+; LGPL-2+; MIT/X11 (BSD like) LGPL-2+ |
| libgstreamer-plugins-bad1.0-0 | 1.24.2-1ubuntu4 | gst-plugins-bad1.0 | BSD (2 clause); BSD (3 clause); GPL-2+; GPL-3+; LGPL; LGPL-2+; LGPL-2.1+; LGPL-2.1,; MIT/X11 (BSD like); MIT/X11 (BSD like) LGPL-2+; MPL-1.1; MPL-1.1 GPL; MPL-1.1 GPL GPL-2+ LGPL (v2 or later) (with incorrect FSF address); MPL-1.1 LGPL-2+; UNKNOWN |
| libgstreamer-plugins-base1.0-0 | 1.24.2-1ubuntu0.7 | gst-plugins-base1.0 | BSD (2 clause); BSD (3 clause); GPL-2+; LGPL-2+; MIT/X11 (BSD like) LGPL-2+ |
| libgstreamer-plugins-good1.0-0 | 1.24.2-1ubuntu1.10 | gst-plugins-good1.0 | BSD; BSD (3 clause); GPL-2+; LGPL; LGPL-2; LGPL-2+; LGPL-2.1+; MIT/X11 (BSD like) LGPL-2+ |
| libgstreamer1.0-0 | 1.24.2-1ubuntu0.2 | gstreamer1.0 | GPL-2+; GPL-3+; LGPL-2+; LGPL-2.1+ |
| libgstrtspserver-1.0-0 | 1.24.2-1 | gst-rtsp-server1.0 | LGPL-2+ |
| libgtk-3-0t64 | 3.24.41-4ubuntu1.3 | gtk+3.0 | Apache-2.0; CC-BY-SA-4.0; Expat; GPL-3+; LGPL-2+; LGPL-2+ and LGPL-2.1+ and Expat; LGPL-2+ and ZPL-2.1; LGPL-2+ or SWL; LGPL-2.1+; SWL; X11R5-permissive; ZPL-2.1; check-gdk-cairo-permissive; other; unencumbered |
| libgtk-3-common | 3.24.41-4ubuntu1.3 | gtk+3.0 | Apache-2.0; CC-BY-SA-4.0; Expat; GPL-3+; LGPL-2+; LGPL-2+ and LGPL-2.1+ and Expat; LGPL-2+ and ZPL-2.1; LGPL-2+ or SWL; LGPL-2.1+; SWL; X11R5-permissive; ZPL-2.1; check-gdk-cairo-permissive; other; unencumbered |
| libgudev-1.0-0 | 1:238-5ubuntu1 | libgudev | LGPL-2+ |
| libgupnp-1.6-0 | 1.6.6-1build3 | gupnp | LGPL-2+ |
| libgupnp-igd-1.6-0 | 1.6.0-3build3 | gupnp-igd | BSD-2-clause; GPL-3; LGPL-2.1+ |
| libharfbuzz0b | 8.3.0-2build2 | harfbuzz | Apache-2.0; CC0-1.0; Expat; FSFAP; FSFUL; FSFULLR; GPL-2+ with AutoConf exception; GPL-2+ with Font exception; GPL-2+ with LibTool exception; GPL-3+; GPL-3+ with AutoConf exception; ISC; LGPL-2.1+; MIT; Monotype; OFL-1.1; UFL-1.0; Unicode |
| libhogweed6t64 | 3.9.1-2.2build1.1 | nettle | Expat; GAP; GPL-2; GPL-2+; GPL-3+ with Autoconf exception; LGPL-2+; LGPL-3+; LGPL-3+ or GPL-2+; public-domain |
| libhwy1t64 | 1.0.7-8.1build1 | highway | Apache-2.0 |
| libicu74 | 74.2-1ubuntu3.2 | icu | GPL-3; MIT |
| libidn2-0 | 2.3.7-2build1.1 | libidn2 | GPL-2+; GPL-3+; LGPL-3+; LGPL-3+ or GPL-2+; Unicode |
| libiec61883-0 | 1.2.0-6build1 | libiec61883 | see the file |
| libimath-3-1-29t64 | 3.1.9-3.1ubuntu2 | imath | imath |
| libinstpatch-1.0-2 | 1.1.6-1build2 | libinstpatch | LGPL-2.1; Public_Domain_1; Public_Domain_2 |
| libjack-jackd2-0 | 1.9.21~dfsg-3ubuntu3 | jackd2 | BSD-2-clause; BSD-3-clause; Expat; GPL-2; GPL-2+; GPL-2~either; GPL-2~or; GPL-3+; LGPL-2+; LGPL-2.1+; public-domain~Kroon |
| libjbig0 | 2.1-6.1ubuntu2 | jbigkit | GPL-2+ |
| libjpeg-turbo8 | 2.1.5-2ubuntu2 | libjpeg-turbo | BSD-3-clause; BSD-BY-LC-NE; Expat; NTP; Zlib; zlib |
| libjpeg8 | 8c-2ubuntu11 | libjpeg8-empty | LGPL-2.1 |
| libjson-c5 | 0.17-1build1 | json-c | Expat |
| libjson-glib-1.0-0 | 1.8.0-2build2 | json-glib | LGPL-2.1+ |
| libjson-glib-1.0-common | 1.8.0-2build2 | json-glib | LGPL-2.1+ |
| libjxl0.7 | 0.7.0-10.2ubuntu6.1 | jpeg-xl | BSD-3-clause-Google; ISC-License |
| libk5crypto3 | 1.20.1-6ubuntu2.12 | krb5 | see the file |
| libkeyutils1 | 1.6.3-3build1 | keyutils | GPL-2+; LGPL-2+ |
| libkmod2 | 31+20240202-2ubuntu7.2 | kmod | GPL-2+; LGPL-2.1+ |
| libkrb5-3 | 1.20.1-6ubuntu2.12 | krb5 | see the file |
| libkrb5support0 | 1.20.1-6ubuntu2.12 | krb5 | see the file |
| liblapack3 | 3.12.0-3build1.1 | lapack | BSD-3-clause; BSD-3-clause-intel |
| liblc3-1 | 1.0.4-3build1 | liblc3 | Apache-2.0 |
| liblcms2-2 | 2.14-2ubuntu0.1 | lcms2 | GPL-2+; GPL-3; IJG; MIT |
| libldacbt-enc2 | 2.0.2.3+git20200429+ed310a0-4ubuntu2 | libldac | Apache-2 |
| libldap2 | 2.6.10+dfsg-0ubuntu0.24.04.1 | openldap | BSD-3-clause; BSD-3-clause-California; BSD-3-clause-variant; BSD-4-clause-California; Beerware; Expat; Expat-ISC; Expat-UNM; F5; FSF-unlimited; FSF-unlimited and GPL-2+ with Autoconf exception; FSF-unlimited and GPL-2+ with Libtool exception; FSF-unlimited and OpenLDAP-2.8; GPL-2+; GPL-2+ with Autoconf exception; GPL-2+ with Libtool exception; GPL-2+ with Libtool exception and GPL-3+ with Libtool exception and GPL-3+; GPL-3+; GPL-3+ with Autoconf exception; GPL-3+ with Libtool exception; JCG; MIT-XC; NeoSoft-permissive; OpenLDAP-2.8; OpenLDAP-2.8 and BSD-3-clause; OpenLDAP-2.8 and BSD-3-clause-variant; OpenLDAP-2.8 and BSD-4-clause-California; OpenLDAP-2.8 and Beerware; OpenLDAP-2.8 and Expat; OpenLDAP-2.8 and Expat-ISC; OpenLDAP-2.8 and Expat-UNM; OpenLDAP-2.8 and FSF-unlimited and GPL-2+ with Libtool exception; OpenLDAP-2.8 and JCG and UMich; OpenLDAP-2.8 and UMich; OpenLDAP-2.8 and UMich and F5; UMich; public-domain |
| liblerc4 | 4.0.0+ds-4ubuntu2 | lerc | Apache-2.0 |
| liblilv-0-0 | 0.24.22-1build1 | lilv | 0BSD; 0BSD or ISC; ISC |
| libllvm20 | 1:20.1.2-0ubuntu1~24.04.3 | llvm-toolchain-20 | APACHE-2-LLVM-EXCEPTIONS; BSD-3-Clause; BSD-3-clause; MIT; Python; solar-public-domain |
| liblrdf0 | 0.6.1-4build1 | liblrdf | FSFUL~documentation; GPL-2; GPL-2+; LGPL-2.1+; X11; public-domain |
| libltc11 | 1.3.2-1build1 | libltc | LGPL-3+ |
| liblz4-1 | 1.9.4-1build1.1 | lz4 | BSD-2-clause; GPL-2+; GPL-2+ or BSD-2-clause |
| liblzma5 | 5.6.1+really5.4.5-1ubuntu0.3 | xz-utils | Autoconf; GPL-2; GPL-2+; LGPL-2.1+; PD; PD-debian; config-h; noderivs; none; permissive-fsf; permissive-nowarranty; probably-PD |
| libmbedcrypto7t64 | 2.28.8-1 | mbedtls | Apache-2.0; Apache-2.0 or GPL-2+; GPL-2+ |
| libmd0 | 1.1.0-2build1.1 | libmd | BSD-2-clause; BSD-2-clause-NetBSD; BSD-3-clause; BSD-3-clause-Aaron-D-Gifford; Beerware; ISC; public-domain-md4; public-domain-md5; public-domain-sha1 |
| libmfx1 | 22.5.4-1 | intel-mediasdk | Apache-2.0; BSD-3-clause; MIT; NTP |
| libmjpegutils-2.1-0t64 | 1:2.1.0+debian-8.1build1 | mjpegtools | see the file |
| libmodplug1 | 1:0.8.9.0-3build1 | libmodplug | Public Domain |
| libmount1 | 2.39.3-9ubuntu6.6 | util-linux | BSD-3-clause; BSD-4-clause; BSLA; GPL-2; GPL-2+; GPL-3+; LGPL; LGPL-2+; LGPL-2.1+; LGPL-3+; MIT; public-domain |
| libmp3lame0 | 3.100-6build1 | lame | BSD-3-clause; GPL-1+; LGPL-2+; LGPL-2.1+; zlib/libpng |
| libmpcdec6 | 2:0.1~r495-2build1 | libmpc | see the file |
| libmpeg2-4 | 0.5.1-9build1 | mpeg2dec | see the file |
| libmpeg2encpp-2.1-0t64 | 1:2.1.0+debian-8.1build1 | mjpegtools | see the file |
| libmpg123-0t64 | 1.32.5-1ubuntu1.1 | mpg123 | LGPL-2.1 |
| libmplex2-2.1-0t64 | 1:2.1.0+debian-8.1build1 | mjpegtools | see the file |
| libmysofa1 | 1.3.2+dfsg-2ubuntu2 | libmysofa | BSD-3-clause; CC-BY-4.0; CC-BY-SA-3.0; cipic; listen-ircam; mit-kemar; public-domain |
| libncurses6 | 6.4+20240113-1ubuntu2.2 | ncurses | BSD-3-clause; MIT/X11; X11 |
| libncursesw6 | 6.4+20240113-1ubuntu2.2 | ncurses | BSD-3-clause; MIT/X11; X11 |
| libneon27t64 | 0.33.0-1.1build3 | neon27 | GPL-2+ |
| libnettle8t64 | 3.9.1-2.2build1.1 | nettle | Expat; GAP; GPL-2; GPL-2+; GPL-3+ with Autoconf exception; LGPL-2+; LGPL-3+; LGPL-3+ or GPL-2+; public-domain |
| libnghttp2-14 | 1.59.0-1ubuntu0.4 | nghttp2 | BSD-2-clause; Expat; GPL-3+ with autoconf exception; MIT; all-permissive |
| libnice10 | 0.1.21-2build3 | libnice | see the file |
| libnorm1t64 | 1.5.9+dfsg-3.1build1 | norm | BSD-2-clause; BSD-3-clause; BSD-4-clause-UC; NRL-2-clause; NRL-3-clause |
| libnpth0t64 | 1.6-3.1build1 | npth | LGPL-2.1+ |
| libnspr4 | 2:4.35-1.1build1 | nspr | MPL-2.0 |
| libnss3 | 2:3.98-1ubuntu0.3 | nss | BSD-3; MPL-2.0; Zlib; public-domain |
| libnuma1 | 2.0.18-1ubuntu0.24.04.1 | numactl | see the file |
| libogg0 | 1.3.5-3build1 | libogg | BSD-3-clause; rfc3533-license; rfc5334-license |
| libopenal-data | 1:1.23.1-4build1 | openal-soft | Apache-2.0; BSD-3-clause; Expat; GPL-2+; GPL-3+; LGPL-2+ |
| libopenal1 | 1:1.23.1-4build1 | openal-soft | Apache-2.0; BSD-3-clause; Expat; GPL-2+; GPL-3+; LGPL-2+ |
| libopenexr-3-1-30 | 3.1.5-5.1build3 | openexr | BSD-3-clause; openexr |
| libopenh264-7 | 2.4.1+dfsg-1 | openh264 | Apache-2.0; BSD-2-clause; Expat; MPL-2.0 |
| libopenjp2-7 | 2.5.0-2ubuntu0.5 | openjpeg2 | BSD-2; BSD-3; LIBPNG; LIBTIFF; LIBTIFF-GLARSON; LIBTIFF-PIXAR; MIT; ZLIB; public-domain |
| libopenmpt0t64 | 0.7.3-1.1build3 | libopenmpt | BSD-3-clause; BSD-3-clause or BSL-1.0; BSL-1.0; GNU-All-Permissive-License; GNU-All-Permissive-License-FSF; GPL-2+ with Autoconf exception; GPL-2+ with LibTool exception; GPL-3+ with AutoConf exception; GPL-3+ with Autoconf Macros exception; X11 |
| libopenni2-0 | 2.2.0.33+dfsg-18 | openni2 | APACHE-2.0; BSD-3-clause-NVIDIA-LICENSE; GPL-3+; Google; LGPL-2.1; LibJPEG |
| libopus0 | 1.4-1build1 | opus | BSD-2-clause; BSD-3-clause |
| liborc-0.4-0t64 | 1:0.4.38-1ubuntu0.1 | orc | see the file |
| libp11-kit0 | 0.25.3-4ubuntu2.2 | p11-kit | Apache-2.0; BSD-3-clause; FSFAP; FSFULLR; GPL-2+ with Autoconf-data exception; GPL-3+ with Autoconf-data exception; ISC; LGPL-2.1+; X11; customFSFUL; customFSFULLRWD |
| libpam-modules | 1.5.3-5ubuntu5.7 | pam | BSD-3-clause or GPL; BSD-tcp_wrappers; Beerware; GPL-2; GPL-2+; GPL-3; GPL-3+ with Bison exception; LGPL-2+; public-domain |
| libpam-modules-bin | 1.5.3-5ubuntu5.7 | pam | BSD-3-clause or GPL; BSD-tcp_wrappers; Beerware; GPL-2; GPL-2+; GPL-3; GPL-3+ with Bison exception; LGPL-2+; public-domain |
| libpam-runtime | 1.5.3-5ubuntu5.7 | pam | BSD-3-clause or GPL; BSD-tcp_wrappers; Beerware; GPL-2; GPL-2+; GPL-3; GPL-3+ with Bison exception; LGPL-2+; public-domain |
| libpam-systemd | 255.4-1ubuntu8.19 | systemd | CC0-1.0; Expat; GPL-2 with Linux-syscall-note exception; GPL-2+; LGPL-2.1+; public-domain |
| libpam0g | 1.5.3-5ubuntu5.7 | pam | BSD-3-clause or GPL; BSD-tcp_wrappers; Beerware; GPL-2; GPL-2+; GPL-3; GPL-3+ with Bison exception; LGPL-2+; public-domain |
| libpango-1.0-0 | 1.52.1+ds-1build1 | pango1.0 | Apache-2; Apache-2 and Bitstream-Vera and OFL-1.1; Bitstream-Vera; Chromium-BSD-style; Example; ICU; LGPL-2+; LGPL-2+ and ICU; LGPL-2+ and LGPL-2.1+; LGPL-2+ and TCL; LGPL-2.1+; OFL-1.1; TCL; Unicode |
| libpangocairo-1.0-0 | 1.52.1+ds-1build1 | pango1.0 | Apache-2; Apache-2 and Bitstream-Vera and OFL-1.1; Bitstream-Vera; Chromium-BSD-style; Example; ICU; LGPL-2+; LGPL-2+ and ICU; LGPL-2+ and LGPL-2.1+; LGPL-2+ and TCL; LGPL-2.1+; OFL-1.1; TCL; Unicode |
| libpangoft2-1.0-0 | 1.52.1+ds-1build1 | pango1.0 | Apache-2; Apache-2 and Bitstream-Vera and OFL-1.1; Bitstream-Vera; Chromium-BSD-style; Example; ICU; LGPL-2+; LGPL-2+ and ICU; LGPL-2+ and LGPL-2.1+; LGPL-2+ and TCL; LGPL-2.1+; OFL-1.1; TCL; Unicode |
| libpciaccess0 | 0.17-3ubuntu0.24.04.3 | libpciaccess | see the file |
| libpcre2-8-0 | 10.42-4ubuntu2.1 | pcre2 | BSD-2-clause; BSD-3-clause; BSD-3-clause-Cambridge with BINARY LIBRARY-LIKE PACKAGES exception; X11; public-domain |
| libpgm-5.3-0t64 | 5.3.128~dfsg-2.1build1 | libpgm | BSD-3-clause; BSD-3-clause and ISC; ISC; LGPL-2+; LGPL-2.1 |
| libpipewire-0.3-0t64 | 1.0.5-1ubuntu3.3 | pipewire | BZIP2; Expat; Expat and LGPL-2.1+; FFTPACK; GPL-2; LGPL-2+; LGPL-2+ and LGPL-2.1+ and Expat; LGPL-2.1+ |
| libpixman-1-0 | 0.42.2-1build1 | pixman | see the file |
| libplacebo338 | 6.338.2-2build1 | libplacebo | CC0; Expat; LGPL-2.1+; LGPL-2.1+ and CC0; LGPL-2.1+ and Zlib; LGPL-2.1+ or Expat; Zlib |
| libpng16-16t64 | 1.6.43-5ubuntu0.7 | libpng1.6 | Apache-2.0; BSD-3-clause; BSD-like-with-advertising-clause; GPL-2+; GPL-2+ or BSD-like-with-advertising-clause; expat; libpng; libpng OR Apache-2.0 OR BSD-3-clause |
| libpocketsphinx3 | 0.8.0+real5prealpha+1-15ubuntu5 | pocketsphinx | BSD-2; BSD-3-clause; GPL-2+ |
| libpostproc57 | 7:6.1.1-3ubuntu5 | ffmpeg | BSD-1-clause; BSD-2-clause; BSD-3-clause; BSL; Expat; GPL-2+; GPL-3+; IJG; ISC; LGPL-2+; LGPL-2.1+; LGPL-2.1+ and BSD-2-clause; LGPL-2.1+ and BSD-3-clause; LGPL-2.1+ and BSL; LGPL-2.1+ and Expat; LGPL-2.1+ and Sundry; Sundry; Zlib; man-page; public-domain |
| libproc2-0 | 2:4.0.4-4ubuntu3.3 | procps | GPL-2.0+; LGPL-2.0+; LGPL-2.1+ |
| libproxy1v5 | 0.5.4-4build1 | libproxy | GPL-2+; GPL-3+; LGPL-2.1+; LGPL-2.1+ or GPL-2+ or NPL-1.1; MPL-1.1; NPL-1.1 |
| libpsl5t64 | 0.21.2-1.1build1 | libpsl | Chromium; MIT; gnulib |
| libpulse0 | 1:16.1+dfsg1-2ubuntu10.1 | pulseaudio | GPL-2+; LGPL-2+; LGPL-2.1+; other |
| libqrencode4 | 4.1.1-1build2 | qrencode | LGPL-2.1+; public-domain |
| librabbitmq4 | 0.11.0-1ubuntu0.2 | librabbitmq | BSD-Author; Expat |
| libraptor2-0 | 2.0.16-3ubuntu0.1 | raptor2 | Apache-2.0; GPL-2+; GPL-3+; LGPL-2.1+; LGPL-2.1+ or GPL-2+ or Apache-2.0; public-domain |
| librav1e0 | 0.7.1-2 | rust-rav1e | BSD-2-Clause; BSD-2-clause; ISC |
| libraw1394-11 | 2.1.2-2build3 | libraw1394 | see the file |
| libreadline8t64 | 8.2-4build1 | readline | GFDL-NIV-1.3+; GPL-2+; GPL-3; GPL-3+; ISC-no-attribution |
| librist4 | 0.2.10+dfsg-2 | librist | BSD-1-clause; BSD-2-clause; ISC; public-domain |
| librsvg2-2 | 2.58.0+dfsg-1ubuntu0.1 | librsvg | 0BSD; Apache-2.0; Apache-2.0, and BSD-2-clause, and BSD-3-clause, and Expat, and Apache-2.0 or Expat or 0BSD, and Apache-2.0 or Boost-1.0, and Apache-2.0 or Expat, and Expat or Unlicense, and MPL-2.0, and Sun-permissive, and zlib; BSD-2-clause; BSD-3-clause; Boost-1.0; CC-zero-waive-1.0-us; Expat; FSFAP; LGPL-2+; MPL-2.0; OFL-1.1; Sun-permissive; Unlicense; zlib |
| librtmp1 | 2.4+20151223.gitfa8646d.1-2build7 | rtmpdump | see the file |
| librubberband2 | 3.3.0+dfsg-2build1 | rubberband | BSD-3-clause; Expat; GPL-2+; Zlib; other-1 |
| libsamplerate0 | 0.2.2-4build1 | libsamplerate | BSD-2-clause; FSFAP; GPL-2+; GPL-3+ |
| libsasl2-2 | 2.1.28+dfsg1-5ubuntu3.2 | cyrus-sasl2 | BSD-2-clause; BSD-2-clause and MIT-CMU; BSD-2.2-clause; BSD-3-Clause-Attribution; BSD-3-Clause-Attribution and IBM-as-is; BSD-3-Clause-Attribution and MIT-Export; BSD-3-clause; BSD-3-clause-JANET; BSD-3-clause-JANET and BSD-3-Clause-Attribution; BSD-3-clause-PADL; BSD-3-clause-PADL and MIT-OpenVision; BSD-4-clause-UC; FSFULLR; FSFULLR and MIT-CMU; GPL-3; GPL-3+; IBM-as-is; MIT-CMU; MIT-Export; MIT-OpenVision; OpenLDAP; RSA-MD |
| libsasl2-modules-db | 2.1.28+dfsg1-5ubuntu3.2 | cyrus-sasl2 | BSD-2-clause; BSD-2-clause and MIT-CMU; BSD-2.2-clause; BSD-3-Clause-Attribution; BSD-3-Clause-Attribution and IBM-as-is; BSD-3-Clause-Attribution and MIT-Export; BSD-3-clause; BSD-3-clause-JANET; BSD-3-clause-JANET and BSD-3-Clause-Attribution; BSD-3-clause-PADL; BSD-3-clause-PADL and MIT-OpenVision; BSD-4-clause-UC; FSFULLR; FSFULLR and MIT-CMU; GPL-3; GPL-3+; IBM-as-is; MIT-CMU; MIT-Export; MIT-OpenVision; OpenLDAP; RSA-MD |
| libsbc1 | 2.0-1build1 | sbc | GPL-2+; LGPL-2.1+ |
| libsdl2-2.0-0 | 2.30.0+dfsg-1ubuntu3.1 | libsdl2 | Apache-2.0; BSD-3-clause; BSD-3-clause or GPL-3 or hidapi-orig, and zlib/libpng; BSD-3-clause-chromium; BSD-3-clause-kitware; BrownUn_UnCalifornia_ErikCorry; Expat; Expat and MIT-open-group; Expat-like; GPL-3; Gareth_McCaughan; LGPL-2.1+; MIT-open-group; Mozilla-permissive; Mozilla-permissive and Expat and zlib/libpng; PublicDomain_David_Ludwig; PublicDomain_Edgar_Simo; PublicDomain_Sam_Lantinga; RSA_Data_Security; SGI-Free-Software-License-B; SunPro; hidapi-orig; zlib-libpng-like-permissive; zlib/libpng; zlib/libpng and Expat-like and Apache-2.0; zlib/libpng and RSA_Data_Security; zlib/libpng and zlib-libpng-like-permissive |
| libseccomp2 | 2.5.5-1ubuntu3.1 | libseccomp | LGPL-2.1 |
| libselinux1 | 3.5-2ubuntu2.1 | libselinux | GPL-2; public-domain |
| libsemanage-common | 3.5-1build5 | libsemanage | GPL-2; LGPL-2.1+ |
| libsemanage2 | 3.5-1build5 | libsemanage | GPL-2; LGPL-2.1+ |
| libsensors-config | 1:3.6.0-9build1 | lm-sensors | see the file |
| libsensors5 | 1:3.6.0-9build1 | lm-sensors | see the file |
| libsepol2 | 3.5-2build1 | libsepol | GPL-2; GPL-2+; LGPL-2.1+; Zlib |
| libserd-0-0 | 0.32.2-1 | serd | 0BSD; BSD-3-clause; ISC |
| libsharpyuv0 | 1.3.2-0.4build3 | libwebp | Apache-2.0; BSD-3-Clause |
| libshine3 | 3.1.1-2build1 | shine | GPL-2+; LGPL-2 |
| libshout3 | 2.4.6-1build2 | libshout | FSFUL; FSFULLR; FSFULLR and GPL-2+ with Libtool exception; FSFULLR~Makefile.in; GPL-2+; GPL-2+ with Autoconf exception; GPL-3+; GPL-3+~file; GPL-3+~file with Autoconf exception; LGPL-2+; NTP~Rushing; X11 |
| libsidplay1v5 | 1.36.60-1build1 | libsidplay | see the file |
| libslang2 | 2.3.3-3ubuntu0.1 | slang2 | GPL-2+ |
| libsmartcols1 | 2.39.3-9ubuntu6.6 | util-linux | BSD-3-clause; BSD-4-clause; BSLA; GPL-2; GPL-2+; GPL-3+; LGPL; LGPL-2+; LGPL-2.1+; LGPL-3+; MIT; public-domain |
| libsnappy1v5 | 1.1.10-1build1 | snappy | BSD-3-Clause; CC-BY-3.0; CC-BY-4.0; MIT; public-domain |
| libsndfile1 | 1.2.2-1ubuntu5.24.04.2 | libsndfile | Apache-2.0; BSD-2-clause; BSD-3-clause; BSD-3-clause and LGPL-2.1+; FSFAP; GPL-2+; GPL-3+; LGPL-2+; LGPL-2.1+; NTP; gsm; sun |
| libsndio7.0 | 1.9.0-0.3build3 | sndio | ISC; ISC-packaging |
| libsodium23 | 1.0.18-1ubuntu0.24.04.1 | libsodium | BSD-2-clause; CC0; GPL-2+; ISC; MIT; public-domain |
| libsord-0-0 | 0.16.16-2build1 | sord | ISC |
| libsoundtouch1 | 2.3.2+ds1-1build1 | soundtouch | LGPL-2.1+ |
| libsoup-3.0-0 | 3.4.4-5ubuntu0.11 | libsoup3 | Expat; LGPL-2+; LGPL-2.1+; MPL-2.0; MPL-2.0 or RSA-Other; RSA-Other |
| libsoup-3.0-common | 3.4.4-5ubuntu0.11 | libsoup3 | Expat; LGPL-2+; LGPL-2.1+; MPL-2.0; MPL-2.0 or RSA-Other; RSA-Other |
| libsoxr0 | 0.1.3-4build3 | libsoxr | LGPL-2.1+; Spherepack; permissive1; permissive2 |
| libspa-0.2-modules | 1.0.5-1ubuntu3.3 | pipewire | BZIP2; Expat; Expat and LGPL-2.1+; FFTPACK; GPL-2; LGPL-2+; LGPL-2+ and LGPL-2.1+ and Expat; LGPL-2.1+ |
| libspandsp2t64 | 0.0.6+dfsg-2.1build1 | spandsp | see the file |
| libspeex1 | 1.2.1-2ubuntu2.24.04.2 | speex | BSD-3-Clause; BSD-3-Clause and custom-1; GFDL-1.1-or-later; LGPL-2.0-or-later; custom-1 |
| libsphinxbase3t64 | 0.8+5prealpha+1-17build2 | sphinxbase | BSD-2-clause; BSD-2-clause-beyond; BSD-3-clause; BSD-3-clause-carnegie; GPL-2+; lucent; u-o-tennesee |
| libsqlite3-0 | 3.45.1-1ubuntu2.11 | sqlite3 | GPL-2+; public-domain |
| libsratom-0-0 | 0.6.16-1build1 | sratom | ISC |
| libsrt1.5-gnutls | 1.5.3-1build2 | srt | BSD-3-clause; LGPL-2.1+; MPL-2.0; Zlib; unlicense |
| libsrtp2-1 | 2.5.0-3build1 | libsrtp2 | BSD-3-clause~Cisco; BSD-3-clause~Ingate; Expat; FSFUL; GPL-2+; GPL-2+ with Autoconf exception; GPL-3+; X11 |
| libss2 | 1.47.0-2.4~exp1ubuntu4.1 | e2fsprogs | Apache-2; BSD-3-Clause; GPL or MIT-US-export; GPL-2; GPL-2+ with Texinfo exception; ISC; Kazlib; LGPL-2; Latex2e |
| libssh-4 | 0.10.6-2ubuntu0.6 | libssh | BSD-2-clause; BSD-3-clause; LGPL-2.1; LGPL-2.1+~OpenSSL; LGPL-2.1+~OpenSSL or BSD-2-clause or BSD-3-clause; public-domain |
| libssh-gcrypt-4 | 0.10.6-2ubuntu0.6 | libssh | BSD-2-clause; BSD-3-clause; LGPL-2.1; LGPL-2.1+~OpenSSL; LGPL-2.1+~OpenSSL or BSD-2-clause or BSD-3-clause; public-domain |
| libssl3t64 | 3.0.13-0ubuntu3.17 | openssl | Apache-2.0; Artistic; Artistic or GPL-1+; GPL-1+ |
| libstdc++6 | 14.2.0-4ubuntu2~24.04.1 | gcc-14 | see the file |
| libsvtav1enc1d1 | 1.7.0+dfsg-2build1 | svt-av1 | BSD-2-clause; BSD-3-Clause-Clear; BSD-3-clause; Expat; ISC; LGPL-2.1+ |
| libswresample4 | 7:6.1.1-3ubuntu5 | ffmpeg | BSD-1-clause; BSD-2-clause; BSD-3-clause; BSL; Expat; GPL-2+; GPL-3+; IJG; ISC; LGPL-2+; LGPL-2.1+; LGPL-2.1+ and BSD-2-clause; LGPL-2.1+ and BSD-3-clause; LGPL-2.1+ and BSL; LGPL-2.1+ and Expat; LGPL-2.1+ and Sundry; Sundry; Zlib; man-page; public-domain |
| libswscale7 | 7:6.1.1-3ubuntu5 | ffmpeg | BSD-1-clause; BSD-2-clause; BSD-3-clause; BSL; Expat; GPL-2+; GPL-3+; IJG; ISC; LGPL-2+; LGPL-2.1+; LGPL-2.1+ and BSD-2-clause; LGPL-2.1+ and BSD-3-clause; LGPL-2.1+ and BSL; LGPL-2.1+ and Expat; LGPL-2.1+ and Sundry; Sundry; Zlib; man-page; public-domain |
| libsystemd-shared | 255.4-1ubuntu8.19 | systemd | CC0-1.0; Expat; GPL-2 with Linux-syscall-note exception; GPL-2+; LGPL-2.1+; public-domain |
| libsystemd0 | 255.4-1ubuntu8.19 | systemd | CC0-1.0; Expat; GPL-2 with Linux-syscall-note exception; GPL-2+; LGPL-2.1+; public-domain |
| libtag1v5 | 1.13.1-1build1 | taglib | BSD-2-clause; BSL-1.0; LGPL-2.1; LGPL-2.1 or MPL-1.1; MPL-1.1 |
| libtag1v5-vanilla | 1.13.1-1build1 | taglib | BSD-2-clause; BSL-1.0; LGPL-2.1; LGPL-2.1 or MPL-1.1; MPL-1.1 |
| libtasn1-6 | 4.19.0-3ubuntu0.24.04.2 | libtasn1-6 | see the file |
| libthai-data | 0.1.29-2build1 | libthai | GPL-2+; LGPL-2.1+ |
| libthai0 | 0.1.29-2build1 | libthai | GPL-2+; LGPL-2.1+ |
| libtheora0 | 1.1.1+dfsg.1-16.1build3 | libtheora | BSD-3-Clause |
| libtiff6 | 4.5.1+git230720-4ubuntu2.6 | tiff | Hylafax |
| libtinfo6 | 6.4+20240113-1ubuntu2.2 | ncurses | BSD-3-clause; MIT/X11; X11 |
| libtwolame0 | 0.4.0-2build3 | twolame | LGPL-2+ |
| libudev1 | 255.4-1ubuntu8.19 | systemd | CC0-1.0; Expat; GPL-2 with Linux-syscall-note exception; GPL-2+; LGPL-2.1+; public-domain |
| libudfread0 | 1.1.2-1build1 | libudfread | GPL-2+ with autoconf-macro exception; LGPL-2.1+ |
| libunibreak5 | 5.1-2build1 | libunibreak | Zlib; unicode-data |
| libunistring5 | 1.1-2build1.1 | libunistring | FreeSoftware; GFDL-NIV-1.2+; GPL-2+; GPL-2+ with distribution exception; GPL-2+ with distribution exception, Expat and GPL-2+; GPL-3+; GPL-3+ or GFDL-NIV-1.2+; LGPL-3+; LGPL-3+ or GPL-2+; X11 |
| libunwind8 | 1.6.2-3build1.1 | libunwind | Expat; GPL-2+ |
| libusb-1.0-0 | 2:1.0.27-1 | libusb-1.0 | see the file |
| libuuid1 | 2.39.3-9ubuntu6.6 | util-linux | BSD-3-clause; BSD-4-clause; BSLA; GPL-2; GPL-2+; GPL-3+; LGPL; LGPL-2+; LGPL-2.1+; LGPL-3+; MIT; public-domain |
| libv4l-0t64 | 1.26.1-4build3 | v4l-utils | BSD-2-clause; BSD-3-clause; BSD-3-clause or GPL-2; BSD-3-clause or GPL-2+; BSD-3-clause or LGPL-2.1; Expat; FSFULLR; GPL-2; GPL-2+; GPL-3+; HPND-sell-variant; LGPL; LGPL-2+; LGPL-2.1; LGPL-2.1+; jpeg-group |
| libv4lconvert0t64 | 1.26.1-4build3 | v4l-utils | BSD-2-clause; BSD-3-clause; BSD-3-clause or GPL-2; BSD-3-clause or GPL-2+; BSD-3-clause or LGPL-2.1; Expat; FSFULLR; GPL-2; GPL-2+; GPL-3+; HPND-sell-variant; LGPL; LGPL-2+; LGPL-2.1; LGPL-2.1+; jpeg-group |
| libva-drm2 | 2.20.0-2ubuntu0.2 | libva | Expat; Expat-advertising; GPL-2+; other |
| libva-x11-2 | 2.20.0-2ubuntu0.2 | libva | Expat; Expat-advertising; GPL-2+; other |
| libva2 | 2.20.0-2ubuntu0.2 | libva | Expat; Expat-advertising; GPL-2+; other |
| libvdpau1 | 1.5-2build1 | libvdpau | Expat; other |
| libvidstab1.1 | 1.1.0-2build1 | libvidstab | GPL-2.0+ |
| libvisual-0.4-0 | 0.4.2-2build1 | libvisual | GPL-2+; LGPL-2+; LGPL-2.1+ |
| libvo-aacenc0 | 0.1.3-2build1 | vo-aacenc | Apache-2.0 |
| libvo-amrwbenc0 | 0.1.3-2build1 | vo-amrwbenc | Apache-2.0 |
| libvorbis0a | 1.3.7-1build3 | libvorbis | BSD-3-Clause; RFC-special |
| libvorbisenc2 | 1.3.7-1build3 | libvorbis | BSD-3-Clause; RFC-special |
| libvorbisfile3 | 1.3.7-1build3 | libvorbis | BSD-3-Clause; RFC-special |
| libvpl2 | 2023.3.0-1build1 | onevpl | Apache-2.0; BSD-3-clause; MIT |
| libvpx9 | 1.14.0-1ubuntu2.3 | libvpx | BSD-3-Clause; ISC; public-domain |
| libvulkan1 | 1.3.275.0-1build1 | vulkan-loader | Apache-2.0; MIT; MIT or Apache-2.0 |
| libwavpack1 | 5.6.0-1build1 | wavpack | BSD-2-clause; BSD-3-clause; public-domain |
| libwayland-client0 | 1.22.0-2.1build1 | wayland | X11 |
| libwayland-cursor0 | 1.22.0-2.1build1 | wayland | X11 |
| libwayland-egl1 | 1.22.0-2.1build1 | wayland | X11 |
| libwebp7 | 1.3.2-0.4build3 | libwebp | Apache-2.0; BSD-3-Clause |
| libwebpmux3 | 1.3.2-0.4build3 | libwebp | Apache-2.0; BSD-3-Clause |
| libwebrtc-audio-processing1 | 0.3.1-0ubuntu6 | webrtc-audio-processing | BSD-3-clause |
| libwildmidi2 | 0.4.3-1build3 | wildmidi | CC-BY-SA-4.0; GPL-3+; LGPL-3+ |
| libx11-6 | 2:1.8.7-1ubuntu0.1 | libx11 | see the file |
| libx11-data | 2:1.8.7-1ubuntu0.1 | libx11 | see the file |
| libx11-xcb1 | 2:1.8.7-1ubuntu0.1 | libx11 | see the file |
| libx264-164 | 2:0.164.3108+git31e19f9-1 | x264 | BSD-3-clause; Expat; GPL-2+; GPL-2+ with other exception; ISC; LGPL-2.1+; public-domain |
| libx265-199 | 3.5-2build1 | x265 | Expat; GPL-2+; ISC; LGPL-2.1+ |
| libxau6 | 1:1.0.9-1build6 | libxau | see the file |
| libxcb-dri3-0 | 1.15-1ubuntu2 | libxcb | see the file |
| libxcb-glx0 | 1.15-1ubuntu2 | libxcb | see the file |
| libxcb-present0 | 1.15-1ubuntu2 | libxcb | see the file |
| libxcb-randr0 | 1.15-1ubuntu2 | libxcb | see the file |
| libxcb-render0 | 1.15-1ubuntu2 | libxcb | see the file |
| libxcb-shm0 | 1.15-1ubuntu2 | libxcb | see the file |
| libxcb-sync1 | 1.15-1ubuntu2 | libxcb | see the file |
| libxcb-xfixes0 | 1.15-1ubuntu2 | libxcb | see the file |
| libxcb-xkb1 | 1.15-1ubuntu2 | libxcb | see the file |
| libxcb1 | 1.15-1ubuntu2 | libxcb | see the file |
| libxcomposite1 | 1:0.4.5-1build3 | libxcomposite | see the file |
| libxcursor1 | 1:1.2.1-1build1 | libxcursor | see the file |
| libxdamage1 | 1:1.1.6-1build1 | libxdamage | see the file |
| libxdmcp6 | 1:1.1.3-0ubuntu6 | libxdmcp | see the file |
| libxext6 | 2:1.3.4-1build2 | libxext | see the file |
| libxfixes3 | 1:6.0.0-2build1 | libxfixes | see the file |
| libxi6 | 2:1.8.1-1ubuntu0.1 | libxi | see the file |
| libxinerama1 | 2:1.1.4-3build1 | libxinerama | see the file |
| libxkbcommon-x11-0 | 1.6.0-1build1 | libxkbcommon | see the file |
| libxkbcommon0 | 1.6.0-1build1 | libxkbcommon | see the file |
| libxml2 | 2.9.14+dfsg-1.3ubuntu3.10 | libxml2 | ISC; MIT-1 |
| libxrandr2 | 2:1.5.2-2build1 | libxrandr | see the file |
| libxrender1 | 1:0.9.10-1.1ubuntu0.1 | libxrender | see the file |
| libxshmfence1 | 1.3-1build5 | libxshmfence | see the file |
| libxslt1.1 | 1.1.39-0exp1ubuntu0.24.04.3 | libxslt | see the file |
| libxss1 | 1:1.2.3-1build3 | libxss | see the file |
| libxtst6 | 2:1.2.3-1.1ubuntu0.1 | libxtst | see the file |
| libxv1 | 2:1.0.11-1.1build1 | libxv |  |
| libxvidcore4 | 2:1.3.7-1build1 | xvidcore | GPL-2+; LGPL-2+ |
| libxxf86vm1 | 1:1.1.4-1build4 | libxxf86vm | see the file |
| libxxhash0 | 0.8.2-2build1 | xxhash | BSD-2-clause; BSD-2-clause or GPL-2+; GPL-2+ |
| libyajl2 | 2.1.0-5build1 | yajl | ISC |
| libzbar0t64 | 0.23.93-4build3 | zbar | see the file |
| libzimg2 | 3.0.5+ds1-1build1 | zimg | GPL-3+ with AutoConf exception; WTFPL-2 |
| libzix-0-0 | 0.4.2-2build1 | zix | 0BSD; 0BSD or ISC; ISC |
| libzmq5 | 4.3.5-1build2 | zeromq3 | LGPL-2.0+; MIT; MPL-2.0 |
| libzstd1 | 1.5.5+dfsg2-2build1.1 | libzstd | BSD-3-clause; BSD-3-clause or GPL-2; Expat; GPL-2; zlib |
| libzvbi-common | 0.2.42-2 | zvbi | BSD-2-Clause; BSD-3-Clause; GPL-2; GPL-2+; GPL-2+ or BSD-3-Clause; LGPL-2+; LGPL-2.1+; MIT |
| libzvbi0t64 | 0.2.42-2 | zvbi | BSD-2-Clause; BSD-3-Clause; GPL-2; GPL-2+; GPL-2+ or BSD-3-Clause; LGPL-2+; LGPL-2.1+; MIT |
| libzxing3 | 2.2.1-3 | zxing-cpp | Apache-2.0; BSD-3-Clause; CC0-1.0; CC0-1.0 or Apache-2.0; Unicode-license-v3 |
| login | 1:4.13+dfsg1-4ubuntu3.2 | shadow | BSD-3-clause; GPL-1; GPL-2+; public-domain |
| logsave | 1.47.0-2.4~exp1ubuntu4.1 | e2fsprogs | Apache-2; BSD-3-Clause; GPL or MIT-US-export; GPL-2; GPL-2+ with Texinfo exception; ISC; Kazlib; LGPL-2; Latex2e |
| mawk | 1.3.4.20240123-1build1 | mawk | CC-BY-3.0; GPL-2.0-only; X11 |
| mesa-libgallium | 25.2.8-0ubuntu0.24.04.5 | mesa | (MIT OR Apache-2.0) AND Unicode-DFS-2016; Apache-2.0; Apache-2.0 OR MIT; BSD-2-clause; BSD-3-google; BSL; GPL; GPL-1+; GPL-2; GPL-2 or MIT; Khronos; MIT; MIT OR Apache-2.0; MLAA; SGI; Unicode-DFS-2016 |
| mount | 2.39.3-9ubuntu6.6 | util-linux | BSD-3-clause; BSD-4-clause; BSLA; GPL-2; GPL-2+; GPL-3+; LGPL; LGPL-2+; LGPL-2.1+; LGPL-3+; MIT; public-domain |
| ncurses-base | 6.4+20240113-1ubuntu2.2 | ncurses | BSD-3-clause; MIT/X11; X11 |
| ncurses-bin | 6.4+20240113-1ubuntu2.2 | ncurses | BSD-3-clause; MIT/X11; X11 |
| ocl-icd-libopencl1 | 2.3.2-1build1 | ocl-icd | BSD-2-Clause |
| openssl | 3.0.13-0ubuntu3.17 | openssl | Apache-2.0; Artistic; Artistic or GPL-1+; GPL-1+ |
| passwd | 1:4.13+dfsg1-4ubuntu3.2 | shadow | BSD-3-clause; GPL-1; GPL-2+; public-domain |
| perl-base | 5.38.2-3.2ubuntu0.6 | perl | Artistic; Artistic or GPL-1+ or Artistic-dist; Artistic-2; Artistic-dist; BSD-3-clause; BSD-3-clause-GENERIC; BSD-3-clause-with-weird-numbering; BSD-4-clause-POWERDOG; BZIP; CC0-1.0; DONT-CHANGE-THE-GPL; Expat; Expat or GPL-1+ or Artistic; FSFAP; GPL-1+; GPL-1+ or Artistic; GPL-1+ or Artistic or Artistic-dist; GPL-1+ or Artistic, and BSD-3-clause-GENERIC; GPL-1+ or Artistic, and BSD-4-clause-POWERDOG; GPL-1+ or Artistic, and Expat; GPL-1+ or Artistic, and Unicode; GPL-2+; GPL-2+ or Artistic; GPL-3+-WITH-BISON-EXCEPTION; LGPL-2.1; REGCOMP; REGCOMP, and GPL-1+ or Artistic; SDBM-PUBLIC-DOMAIN; TEXT-TABS; Unicode; ZLIB |
| procps | 2:4.0.4-4ubuntu3.3 | procps | GPL-2.0+; LGPL-2.0+; LGPL-2.1+ |
| readline-common | 8.2-4build1 | readline | GFDL-NIV-1.3+; GPL-2+; GPL-3; GPL-3+; ISC-no-attribution |
| sed | 4.9-2ubuntu0.24.04.1 | sed | BSD-4-clause-UC; BSL-1; GFDL-NIV-1.3+; GPL-3+; GPL-3+ and ISC; ISC; X11; pcre |
| sensible-utils | 0.0.22 | sensible-utils | All-permissive; BSD-2-clause; GPL-2+; configure; installsh |
| session-migration | 0.3.9build1 | session-migration | LGPL-3+ |
| shared-mime-info | 2.4-4 | shared-mime-info | see the file |
| systemd | 255.4-1ubuntu8.19 | systemd | CC0-1.0; Expat; GPL-2 with Linux-syscall-note exception; GPL-2+; LGPL-2.1+; public-domain |
| systemd-dev | 255.4-1ubuntu8.19 | systemd | CC0-1.0; Expat; GPL-2 with Linux-syscall-note exception; GPL-2+; LGPL-2.1+; public-domain |
| systemd-sysv | 255.4-1ubuntu8.19 | systemd | CC0-1.0; Expat; GPL-2 with Linux-syscall-note exception; GPL-2+; LGPL-2.1+; public-domain |
| sysvinit-utils | 3.08-6ubuntu3 | sysvinit | GPL-2.0; GPL-2.0+; GPL-3.0; LGPL-2.1+ |
| tar | 1.35+dfsg-3ubuntu0.4 | tar | GPL-2+; GPL-3+; GPL-3+ with Bison exception; LGPL-2.1+; LGPL-3+ |
| timgm6mb-soundfont | 1.3-5 | timgm6mb-soundfont | GPL-2; GPL-3+ |
| ubuntu-keyring | 2023.11.28.1 | ubuntu-keyring | see the file |
| ubuntu-mono | 24.04-0ubuntu1 | ubuntu-themes | CC-BY-SA-3.0; GPL-3 |
| unminimize | 0.2.1 | unminimize | GPL-2.0+ |
| util-linux | 2.39.3-9ubuntu6.6 | util-linux | BSD-3-clause; BSD-4-clause; BSLA; GPL-2; GPL-2+; GPL-3+; LGPL; LGPL-2+; LGPL-2.1+; LGPL-3+; MIT; public-domain |
| x11-common | 1:7.7+23ubuntu3 | xorg | see the file |
| xkb-data | 2.41-2ubuntu1.1 | xkeyboard-config | see the file |
| zlib1g | 1:1.3.dfsg-3.1ubuntu2.2 | zlib | Zlib |
