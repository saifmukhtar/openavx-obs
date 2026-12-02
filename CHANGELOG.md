# Changelog

All notable changes to **openavx-obs** are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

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
