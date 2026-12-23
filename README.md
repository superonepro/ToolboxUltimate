# ToolboxUltimate

**50 background tools for Windows. One shortcut away.**

ToolboxUltimate is a lightweight native Windows app with a modern dark interface. Close the window and it keeps running in the system tray, so global shortcuts remain available while you use other apps.

![ToolboxUltimate](docs/screenshots/01-hero.png)

## Highlights

- Color picker with HEX/RGB copy
- Region and full-screen screenshots
- Clipboard history and clipboard text transformations
- Quick notes, to-do capture, Pomodoro, timer and break reminders
- Keep Awake, mouse jiggler and auto clicker
- Always-on-top and window opacity controls
- Media, volume, display and lock shortcuts
- System, battery, disk, network and process information
- SHA-256 file hashing, duplicate finder, batch rename, image resizing and ZIP creation
- Secure password and UUID generators
- Web search, translation and URL opening from the clipboard
- English by default, Italiano included
- Customizable global shortcut for every tool
- Optional start with Windows and start minimized in the tray

## Screenshots

| Color Picker | Clipboard History |
| --- | --- |
| ![Color Picker](docs/screenshots/02-color-picker.png) | ![Clipboard History](docs/screenshots/04-clipboard.png) |

| Focus Tools | Settings |
| --- | --- |
| ![Focus Tools](docs/screenshots/05-focus.png) | ![Settings](docs/screenshots/09-settings.png) |

## Download

Download `ToolboxUltimate.exe` from the repository's **Releases** page.

Windows SmartScreen may show a warning because the executable is not code-signed. Only run builds downloaded from this repository or built from this source code.

## Usage

1. Launch `ToolboxUltimate.exe`.
2. Choose a tool from the sidebar or press its global shortcut.
3. Close the window to hide the app in the system tray.
4. Right-click the tray icon and choose **Exit** to close it completely.
5. Open **Settings** to change language, startup behavior, notifications and shortcuts.

Settings are stored in:

```text
%APPDATA%\ToolboxUltimate\settings.ini
```

## Build from source

ToolboxUltimate is written in native C++ with Win32. It does not use Electron.

With [Zig](https://ziglang.org/download/) available in `PATH`, run:

```powershell
.\build.ps1
```

The script creates `ToolboxUltimate.exe` in the repository root.

## Privacy

ToolboxUltimate runs locally. Clipboard history is kept in memory while the app is running and is not uploaded. Web search and translation tools open the copied text in your browser only when you run them.

## License

MIT License. See [LICENSE](LICENSE).
