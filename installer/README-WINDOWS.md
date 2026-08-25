# Windows installer

The project builds a graphical installer named `windows_installer.exe`.

The installer:
- supports Windows 10/11 x64;
- installs Minimal Browser into `Program Files\Minimal Browser`;
- creates a Start Menu entry under `Minimal Browser`;
- creates a desktop shortcut;
- adds an uninstaller and Windows Apps & Features registration;
- can optionally install the official Cloudflare WARP client.

## Build

Run `installer\\build-windows.ps1` from a Windows machine with Qt 6.9.3, Visual Studio 2022 and NSIS installed. The script builds the browser, deploys Qt dependencies and creates `windows_installer.exe`.

The GitHub Actions workflow can also build it automatically on Windows.
