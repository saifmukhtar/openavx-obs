# OpenAVX for OBS Studio (`openavx-obs`)

OBS Studio plugin for **[OpenAVX](https://github.com/saifmukhtar/openavx)** (`libopenavx`) — stream and receive low-latency video, multi-channel audio, HDR metadata, and tally between OBS Studio instances or OpenAVX CLI tools over LAN and WAN.

* **Core Library & CLI:** [github.com/saifmukhtar/openavx](https://github.com/saifmukhtar/openavx) (pinned to `v0.4.0`)
* **Plugin Downloads:** [Releases](https://github.com/saifmukhtar/openavx-obs/releases)

> **Testing Status (`0.1.0`):**
> This is an early testing release — **not every feature is fully tested or guaranteed to work across all setups yet** (e.g., Cloud/WAN relay, failover, PTZ, and all hardware encoder paths). Current testing focuses on:
> * **OBS ↔ OBS:** Two OBS Studio instances (sender + receiver).
> * **OBS ↔ OpenAVX CLI (Native Desktop Capture):** Download the standalone OpenAVX CLI from [OpenAVX Releases](https://github.com/saifmukhtar/openavx/releases) (`v0.4.1`+ for Linux Wayland support), run `openavx capture` (or `openavx pattern`) on the sender machine, and add an **OpenAVX Source** in OBS to receive it.

---

## What It Adds to OBS Studio

| Component | Purpose | Key Capabilities |
| :--- | :--- | :--- |
| **OpenAVX Source** | Receive an OpenAVX stream in a scene | `LAN` / `Cloud` / `Custom` presets, mDNS discovery, `ip:port` & `openavx://` relay, `Lowest Latency` or `FrameSync`, HDR (`PQ`/`HLG`), failover, PTZ, E2EE |
| **Tools → OpenAVX Output Settings** | Broadcast OBS Program & Preview | Main Program & Studio Mode Preview outputs, hardware-first H.264/HEVC/AV1 or SpeedHQ/raw, HTTP `fMP4` preview (`:8080`), RTSP 1.0 (`:8554`) |
| **OpenAVX ISO Filters** | Send a single source's video/audio | Dedicated per-source video+audio (`openavx_filter`) and audio-only (`openavx_audio_filter`) transmitters |

---

## Quick Install

Download the archive for your OS from **[Releases](https://github.com/saifmukhtar/openavx-obs/releases)** (`libopenavx` is already bundled inside the plugin package — you do **not** need to install `libopenavx` separately):

* **Linux (`openavx-obs-*-x86_64-ubuntu-gnu.tar.xz`):** Extract and copy `openavx-obs.so` + `libopenavx.so.0` into `~/.config/obs-studio/plugins/openavx-obs/bin/64bit/` and `locale/` into `~/.config/obs-studio/plugins/openavx-obs/data/` (or extract system-wide to `/usr`).
* **Windows (`openavx-obs-*-windows-x64.zip`):** Extract and copy the `openavx-obs` folder into `%APPDATA%\obs-studio\plugins\` (or `C:\ProgramData\obs-studio\plugins\`).
* **macOS (`openavx-obs-*-macos-universal.tar.xz`):** Extract and move `openavx-obs.plugin` into `~/Library/Application Support/obs-studio/plugins/`.

---

## Building from Source

### Prerequisites
* CMake `>= 3.28`, Ninja (recommended on Linux), C/C++ compiler
* OBS Studio 30+ dev headers (`libobs`, `obs-frontend-api`) and Qt6 (`Core`, `Widgets`)
* [OpenAVX](https://github.com/saifmukhtar/openavx) (`libopenavx`), resolved via:
  1. Installed CMake package (`find_package(openavx)`), or
  2. Local checkout at `OPENAVX_DIR` (defaults to `../openavx`), or
  3. Automatic `FetchContent` from `https://github.com/saifmukhtar/openavx.git` (`OPENAVX_GIT_TAG=v0.4.0`).

### Linux Example
```bash
cmake -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo \
  -DOPENAVX_DIR=../openavx
cmake --build build -j
```

Cross-platform presets are in [`CMakePresets.json`](CMakePresets.json).

---

## License

Licensed under the GNU General Public License v2.0 or later — see [`LICENSE`](LICENSE).
