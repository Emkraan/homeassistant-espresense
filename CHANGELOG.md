# Changelog

All notable changes to this build are listed here. Upstream ESPresense changes are in the upstream release notes: https://github.com/ESPresense/ESPresense/releases

## Unreleased

### Fixed
- The sync to upstream v5.0.1 had dropped the `net_lost_reboot` watchdog and the firmware address of this repository. A node on v5.0.1-emkraan.1 had no watchdog, and its next update would have installed the official firmware. Both are back, and a check fails when a sync drops them again.

### Added
- `net_lost_reboot` setting: restart the node when WiFi or MQTT has been lost for the configured number of minutes (0 to 1440, default 0 = off).

### Changed
- Firmware update URL points at the releases of this repository.
- Repository standard files (CI gate, issue forms, CODEOWNERS, renovate.json, SECURITY.md, NOTICE, README) added; upstream automation that does not apply to this fork removed.
