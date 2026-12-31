# Changelog

All notable changes to SnipFix are listed here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), versions follow
[Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Changed

- The documentation names Windows 10 1709 as the oldest version, not 1607: Windows cannot report the SDR white level
  before that.

### Fixed

- The live test could delete a screenshot that was not its own. It now deletes only new files of the size it expects.
- The live test looked for screenshots in a folder of the author's PC first. It now uses `Pictures\Screenshots`, or the
  folder given with `-Screenshots`.

## [1.1.0] - 2026-12-31

### Added

- Snipaste's hotkeys: Snip (F1), Snip and copy (Ctrl+F1), Custom snip, or whatever is set instead. They are read from
  Snipaste's `config.ini` and re-read when it changes. Snips started from its tray icon, the command line or a custom
  command, delayed snips and a `config.ini` moved elsewhere are not covered
  ([#1](https://github.com/oviron/SnipFix/issues/1)).

### Fixed

- Many slow Chromium windows no longer hold up the keyboard: the time spent waiting for them before a capture is
  limited.
- Pressing a key while the brightness is being restored can no longer leave the screen dimmed.

Checked with Snipaste 2.11.3 for timing and hotkeys; not yet on a real HDR display, nor with the Microsoft Store
version.

## [1.0.0] - 2026-10-22

First release.

### Added

- Exact colours in screenshots of Chromium and Electron windows with HDR on: SDR white is set to 80 nits while a
  screenshot is taken, then your level is restored.
- Snipping Tool, however it is started, Win+PrtScn and Alt+PrtScn.
- A safety timer, and recovery on the next start if SnipFix was killed while the level was lowered.
- Tray icon with **Start with Windows** and **Exit**, in English and Russian.

[Unreleased]: https://github.com/oviron/SnipFix/compare/v1.1.0...HEAD
[1.1.0]: https://github.com/oviron/SnipFix/compare/v1.0.0...v1.1.0
[1.0.0]: https://github.com/oviron/SnipFix/releases/tag/v1.0.0
