# Changelog

## v1.0.0

First release of Epona Fix, a temporary workaround for faster right-stick camera rotation on Epona when Free Camera is enabled (TwilitRealm/dusklight#2710).

### Fixed
- With Free Camera on, horseback yaw no longer applies the right stick a second time, so rotation speed matches on foot. Pitch was not affected.

### Added
- Continuous integration builds for Linux (x86_64, aarch64), macOS (arm64, x86_64), iOS (arm64), Windows (amd64, arm64) and Android (aarch64). Each release bundles these platforms into one `.dusk`.
- Mod icon, banner and MIT license.

### Known limitations
- The first stick push after enabling Free Camera can still be applied once by the horseback camera, because Free Camera only takes over after the stick has moved.
- This is a workaround. The proper fix belongs in Dusklight's `src/d/d_camera.cpp`.
