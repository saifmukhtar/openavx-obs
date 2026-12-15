# Changelog

All notable changes to **openavx-obs** are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.2.1] - 2026-12-15

### Added
- **Windows `.exe` Installer:** Added an Inno Setup 6 installer (`openavx-obs-0.2.1-windows-x64-setup.exe`) in CI alongside the `.zip` archive, installing into `%ProgramData%\obs-studio\plugins` with an uninstaller entry.
- **2-Click Diagnostics & Issue Reporting:** Added a **Diagnostics** tab plus **Copy Diagnostics** and **Report Issue** buttons in **Tools → OpenAVX Output Settings** (capturing environment info, Windows `opus.dll` preload status, sanitized config, live status, and recent `[openavx-obs]` / `[core/...]` logs), paired with `.github/ISSUE_TEMPLATE/test-report.yml`.

## [0.2.0] - 2026-12-12

Updated core engine dependency to **OpenAVX `v0.5.2`** (`libopenavx`).

### Added
- **Windows `libopus 1.6.1` Bundling:** Built, staged, and preloaded `opus.dll` (`1.6.1`) alongside `openavx.dll` in `openavx-obs/bin/64bit` (with `OPUS-LICENSE.txt` in `data/`) so Windows OBS builds support Opus audio out of the box.

### Changed
- **Core Engine Upgrade (`v0.4.0` → `v0.5.2`):** Pinned `OPENAVX_GIT_TAG` to `v0.5.2`, bringing 10-bit HDR decode, FFmpeg 9.x (`63`/`61`) runtime probing, Win32 WASAPI loopback recovery, and TSan/RUDP concurrency fixes.

## [0.1.0] - 2026-12-03

Initial testing release pinned to **OpenAVX `v0.4.0`** (`libopenavx`).

### Added
- **OpenAVX Source (`openavx_source`):**
  - Sectioned Properties UI (`General`, `Video & Network`, `Failover`, `PTZ & Remote Recording`, `Sync Cloud Tally Light`) with `LAN` / `Cloud` / `Custom` preset modes (`#9`).
  - Non-blocking mDNS discovery, `ip:port` / `openavx://` relay connection, `Lowest Latency` and `FrameSync` modes, HDR `BT.2100 PQ`/`HLG` metadata support, failover + auto-revert, PTZ/remote recording, Cloud Tally sync, and `TCP`/`RUDP`/`UDP` + E2EE passphrase.
- **OpenAVX Outputs (`openavx_output`, `openavx_video_output`) & Tools Dialog:**
  - 3-tab `Tools -> OpenAVX Output Settings` dialog for Main Program and Preview outputs, hardware-first codec selection (`AV1 > HEVC > H.264`, `SpeedHQ`, uncompressed), HTTP `fMP4` Web Preview, RTSP 1.0 server, and persistent OBS user config.
- **Dedicated ISO Output Filters (`openavx_filter`, `openavx_audio_filter`):**
  - Per-source video+audio and audio-only ISO OpenAVX transmitters.

### Fixed
- Hardened `FrameSync` recovery, resolution-change logging, and UI labels (`#8`, `#9`).
- Pinned `OPENAVX_GIT_TAG` to `v0.4.0`.
