<div align="center">

<a href="https://github.com/oviron/SnipFix"><img src="https://raw.githubusercontent.com/oviron/oviron/main/brand/banner-SnipFix.jpg" alt="SnipFix: exact screenshot colours on Windows with HDR on" width="100%"></a>

# SnipFix

**English** · [Русский](README.ru.md)

<p>
<a href="https://github.com/oviron/SnipFix/releases/latest"><img src="https://img.shields.io/github/v/release/oviron/SnipFix?style=flat-square&color=1FD1B2&labelColor=162B3D" alt="Latest release"></a>
<a href="https://github.com/oviron/SnipFix/actions/workflows/build.yml"><img src="https://img.shields.io/github/actions/workflow/status/oviron/SnipFix/build.yml?branch=master&style=flat-square&label=build&labelColor=162B3D" alt="Build status"></a>
<img src="https://img.shields.io/badge/Windows-10%201709%2B%20%7C%2011-2B6CB0?style=flat-square&labelColor=162B3D" alt="Windows 10 1709 or later, Windows 11">
<a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-2B6CB0?style=flat-square&labelColor=162B3D" alt="MIT license"></a>
</p>

</div>

With HDR on, Windows screenshots of browsers and Electron apps (Edge, Chrome, Discord, VS Code, Steam) can come
out overexposed. SnipFix is a small tray program that keeps their colours exact. You go on using the tools you
already have: Snipping Tool, PrtScn or Snipaste.

**Status:** stable, 64-bit Windows 10 1709 or later and Windows 11. Snipaste support is new in 1.1.0: its timing and
hotkeys were checked with Snipaste 2.11.3, but not yet on a real HDR display, nor with the Microsoft Store version.

## What it fixes

A Chromium window in HDR mode, with SDR content brightness at 240 nits:

| Colour on the page | Ordinary screenshot | With SnipFix |
|---|---|---|
| ![#00CE7A](https://img.shields.io/badge/%2300CE7A-00CE7A?style=flat-square) | ![#00FFCA](https://img.shields.io/badge/%2300FFCA-00FFCA?style=flat-square) | ![#00CE7A](https://img.shields.io/badge/%2300CE7A-00CE7A?style=flat-square) |
| ![#808080](https://img.shields.io/badge/%23808080-808080?style=flat-square) | ![#D2D2D2](https://img.shields.io/badge/%23D2D2D2-D2D2D2?style=flat-square) | ![#808080](https://img.shields.io/badge/%23808080-808080?style=flat-square) |

These are swatches drawn from the colour values, not screenshots. Snipping Tool's own "HDR screenshot color
corrector" is no way out: it tone-maps every capture, and white becomes `#E1E1E1`.

## Features

- **Snipping Tool**, however you start it: Win+Shift+S, PrtScn, its New button.
- **Win+PrtScn and Alt+PrtScn**, and plain PrtScn when it does not open Snipping Tool.
- **Snipaste hotkeys**: Snip (F1), Snip and copy (Ctrl+F1), Custom snip, or whatever you set instead.
- **Your brightness comes back** right after the capture. If SnipFix is killed in the middle of one, its next start
  restores it.
- **One 13.5 KB file**: no installer, no runtime. Between screenshots it sleeps.

## Install

1. Download `SnipFix.exe` from the [latest release](https://github.com/oviron/SnipFix/releases/latest) and put it in
   a folder where it can stay.
2. Run it. An amber icon with the letter **H** appears in the tray, possibly behind the `^` arrow.
3. Turn off the HDR correction in your screenshot tool, otherwise it changes colours that are already right:
   - Snipping Tool: "HDR screenshot color corrector";
   - Snipaste: "Adjust colors for screenshots taken on HDR monitors" (Snip > Display). It greys out bright colours, and it can
     use a frame from before the key press.

The file is not signed, so SmartScreen may warn about it. To check the download, compare this with
`SnipFix.exe.sha256` from the same release:

```powershell
Get-FileHash .\SnipFix.exe
```

### Requirements

- 64-bit Windows 10 1709 or later, or Windows 11.
- HDR turned on and SDR content brightness above 80 nits. Otherwise there is nothing to fix, and SnipFix does nothing.

### Permissions

SnipFix runs as a normal user and never asks for administrator rights. It uses a keyboard hook to notice PrtScn and
Snipaste's hotkeys before a capture starts; no key is stored or changed. It has no network code.

### Running, autostart, exit

Take screenshots as usual. The screen dims for about a quarter of a second: that is the fix at work.

Right-click the tray icon for **Start with Windows** and **Exit**. There are no other settings. Autostart remembers
where the file is, so if you move it, turn autostart off and on again. The menu is in English or Russian, following
Windows.

## How it works

### The problem

With HDR on, Windows shows SDR apps at the "SDR content brightness" level (say 240 nits; scRGB 1.0 = 80 nits, so SDR
white = 3.0). Normal 8-bit windows are boosted by the compositor, and screen capture gets their original pixels:
exact.

Chromium and Electron windows switch their whole window to an FP16 scRGB backbuffer as soon as they show any image
whose colour space is not exactly sRGB: a Display P3 photo, an HDR image, even a PNG with `gAMA` + `cHRM` chunks
(Metacritic's ESRB rating logo is one). See `ui/display/win/screen_win.cc` ("Use HDR color spaces only when there is
WCG or HDR content on the screen") and `cc/paint/paint_image.cc` in Chromium. They then multiply their SDR colours by 3
themselves, and every capture path (GDI, Win+PrtScn, Snipping Tool with its corrector off) clips at 1.0.

### The fix

For the moment a screenshot is taken, SnipFix sets SDR white to 80 nits, so the multiplier becomes 1, and sends
`WM_DISPLAYCHANGE` to Chromium windows. They read the level only at start-up and on that message, and repaint in about
30 ms. Then it puts your level back.

```mermaid
sequenceDiagram
    participant You
    participant Windows
    participant SnipFix
    participant Chromium as Chromium windows
    You->>Windows: Win+Shift+S
    Windows-->>SnipFix: Snipping Tool overlay created
    SnipFix->>Windows: SDR white to 80 nits
    SnipFix->>Chromium: WM_DISPLAYCHANGE
    Chromium->>Chromium: repaint with multiplier 1
    Windows->>Windows: screen captured, colours exact
    Windows-->>SnipFix: overlay shown
    SnipFix->>Windows: 50 ms later, your level back
    SnipFix->>Chromium: WM_DISPLAYCHANGE
```

| Capture | What starts the fix | When your level is back |
|---|---|---|
| Snipping Tool | its overlay window (`SnipOverlayRootWindow`) is created, about 150 ms before the screen is captured | 50 ms after the overlay is shown; the frame is frozen by then |
| Win+PrtScn, Alt+PrtScn, PrtScn | the key, before it reaches Windows | after 250 ms |
| Snipaste hotkeys | the key, before it reaches Snipaste | 50 ms after Snipaste shows its overlay |

Snipaste's hotkeys are read from its `config.ini` (next to `Snipaste.exe`, or in the package folder of the Store
version) and re-read when the file changes.

**If something goes wrong.** If an overlay does not appear, a timer restores the level: after 2 s for Snipping
Tool, 1 s for Snipaste. While it is lowered, the original level is kept in `HKCU\Software\SnipFix\Pending`; if SnipFix
is killed at that moment, the next start puts it back.

## Limits

- Real HDR content (a game, an HDR video) still clips in an SDR screenshot, as before.
- Not covered in Snipaste: snips started from its tray icon, the command line or a custom command, delayed snips, and
  a `config.ini` moved elsewhere.
- Windows does not show a normal program the keys pressed while an administrator window is in front, so the PrtScn and
  Snipaste hotkeys are not covered there. Snipping Tool is recognised by its window, not by a key.
- The SDR white level is set with `DisplayConfigSetDeviceInfo` and the private type `0xFFFFFFEE`, the call behind the
  Settings slider (Twinkle Tray uses it too). A Windows update could change it; SnipFix would then simply stop helping.

## Update and uninstall

**Update:** choose **Exit** in the tray menu, replace `SnipFix.exe` with the new one, start it. Autostart stays as it was
if the file is in the same place. Changes are listed in the [changelog](CHANGELOG.md).

**Uninstall:** untick **Start with Windows**, choose **Exit**, delete `SnipFix.exe`. At most an empty registry
key remains, which you can remove too:

```powershell
reg delete "HKCU\Software\SnipFix" /f
```

## Troubleshooting

**Colours are dull or white is grey.** The HDR correction of Snipping Tool or Snipaste is still on, see
[Install](#install).

**Colours are still overexposed.** Check that the tray icon is there, that the shot does not show real HDR content, and
that the way you took it is not listed in [Limits](#limits).

**The screen stayed dim.** SnipFix was probably killed in the middle of a capture. Start it again: it restores the level
it had saved. It tries only once, and only on a display that is on and still at 80 nits. If that does not help, use the
"SDR content brightness" slider in Settings > System > Display > HDR.

**Nothing happens when I run it.** A second copy exits silently. Look for the icon behind the `^` arrow in the tray.

Something else? [Open an issue](https://github.com/oviron/SnipFix/issues) with your Windows version, the app in the
screenshot and how you took it.

## Development

Plain C and the Windows API, without the C runtime. Release builds use LLVM-MinGW 20261006 and are reproducible.

```sh
CC=x86_64-w64-mingw32-clang ./build.sh   # build/SnipFix.exe with LLVM-MinGW
./build.sh                               # the same with MinGW-w64 GCC
./build.sh test                          # unit tests of the state machine, any OS
```

`tests/live_test.ps1` tests SnipFix with the real Snipping Tool: a page with reference colours and a `gAMA` +
`cHRM` PNG in a separate Edge instance, every capture path, the dimming time, restoring, and crash recovery.
Snipaste is tested too if it is running.

- It needs PowerShell 7, Microsoft Edge, HDR on with SDR content brightness at 240 nits, and Snipping Tool that opens on
  PrtScn, saves screenshots automatically and has its HDR correction off.
- It stops a running SnipFix, starts `build/SnipFix.exe` (or the one given with `-Exe`) and leaves it running.
- Screenshots are expected in `Pictures\Screenshots`; if Snipping Tool saves elsewhere, give that folder with
  `-Screenshots`.
- It deletes its own screenshots from that folder. Do not take others meanwhile: one of the same size would
  be deleted too.
- `-NoSnipFix` is a control run without SnipFix, where everything on the FP16 window fails. Exit SnipFix first: the
  script does not do it.

CI runs the unit tests with GCC and clang, builds with both, and checks that the exe imports nothing but
`kernel32`, `user32`, `shell32`, `gdi32` and `advapi32`.

[Contributing](https://github.com/oviron/.github/blob/main/CONTRIBUTING.md) ·
[Security](https://github.com/oviron/.github/blob/main/SECURITY.md)

## Related projects

- [Switchy](https://github.com/oviron/Switchy): switch the keyboard layout with Caps Lock. Same idea: one tiny exe, no
  runtime.
- [discord-drover-rs](https://github.com/oviron/discord-drover-rs): proxy for Discord on Windows, in Rust.

## License

[MIT](LICENSE)
