# Minimal Browser

Qt 6 / Qt WebEngine browser for Linux and Windows 10/11 x64.

## Linux

```bash
chmod +x build-linux.sh
./build-linux.sh
./build-linux/MinimalBrowser
```

The Linux binary is `build-linux/MinimalBrowser`.

## Windows installer from Linux

Install Git and GitHub CLI, then authenticate once:

```bash
sudo pacman -S git github-cli
./build-windows-from-linux.sh
```

The script initializes Git if needed, creates/pushes a GitHub repository if no remote exists, starts a Windows GitHub Actions runner, builds Qt WebEngine with MSVC, creates an NSIS installer, and downloads `MinimalBrowser-Setup.exe` to the project root.

For an existing GitHub repository, add its remote normally and run the same command.

## Features

- Tabs and tab closing
- Search/address bar
- Google and DuckDuckGo
- Persistent browsing history (`Ctrl+H`)
- Incognito tabs (`Ctrl+Shift+N`)
- Downloads
- Animated new-tab page
- Cloudflare WARP control through `warp-cli`
- Windows 10/11 x64 installer
- No bundled sound files or Qt Multimedia dependency
