<p align="center">
  <img src="https://raw.githubusercontent.com/ojooubeh/openconnect-plus/main/README-assets/openconnect-plus-icon.png" width="256" alt="OpenConnect+ custom application icon">
</p>

<h1 align="center">OpenConnect+</h1>

<p align="center"><strong>A Windows desktop client for SSL VPN connections</strong></p>

<p align="center">
  <a href="README.fa.md"><img src="https://img.shields.io/badge/%D9%81%D8%A7%D8%B1%D8%B3%DB%8C-%D8%B1%D8%A7%D9%87%D9%86%D9%85%D8%A7%DB%8C_%D9%81%D8%A7%D8%B1%D8%B3%DB%8C-2f6f8f?style=for-the-badge" alt="راهنمای فارسی"></a>
  <a href="https://github.com/ojooubeh/openconnect-plus/releases"><img src="https://img.shields.io/badge/version-1.0.0-536878?style=for-the-badge" alt="Version 1.0.0"></a>
  <a href="https://github.com/ojooubeh/openconnect-plus/releases"><img src="https://img.shields.io/badge/platform-Windows%20x64-536878?style=for-the-badge" alt="Windows x64"></a>
  <a href="LICENSE.txt"><img src="https://img.shields.io/badge/source%20license-GPL--2.0--or--later-536878?style=for-the-badge" alt="GPL-2.0-or-later"></a>
</p>

> **[Read this documentation in Persian — راهنمای فارسی](README.fa.md)**

## Contents

- [Overview](#overview)
- [Project status](#project-status)
- [Features](#features)
- [Downloads](#downloads)
- [Build from source](#build-from-source-windows)
- [Credits](#base-projects-acknowledgements-and-credits)
- [Licensing](#licensing-and-third-party-components)
- [Qt LGPL replacement guide](docs/LGPL-RELINKING.md)
- [Contributing](#contributing-and-reporting-issues)

## Overview

**OpenConnect+** is a Windows-focused, community-maintained fork of **[OpenConnect GUI](https://gitlab.com/openconnect/openconnect-gui)**. It uses the upstream GUI **1.6.2** source baseline and the **OpenConnect 9.21** VPN engine.

OpenConnect+ keeps the upstream project's purpose—a straightforward graphical client for enterprise SSL VPNs—while adding per-server password retention, encrypted profile backup/restore, appearance options, a GitHub-based update check, and a client-side request to enable Perfect Forward Secrecy (PFS) for every GUI-created VPN session.

> **PFS note:** OpenConnect+ explicitly requests PFS from the OpenConnect engine for each new session. The final negotiated cipher suite and security properties remain dependent on the VPN server and its configuration. This setting cannot force a server to support PFS, and it does not bypass certificate validation.

## Project status

- Fork version: **1.0.0**
- Upstream GUI baseline: **OpenConnect GUI 1.6.2**
- VPN engine: **OpenConnect 9.21**
- Target platform: **Windows x64 (MSYS2/UCRT64 build)**
- Application executable: `openconnect-plus.exe`
- Default installation directory: `C:\\Program Files\\OpenConnect-Plus`

The project is under active maintenance. Binary releases are published only after the corresponding-source, third-party licensing, and library replacement/relinking requirements have been verified. See [RELEASE-LICENSE-CHECKLIST.md](RELEASE-LICENSE-CHECKLIST.md) for the release policy.

## Features

### Features added by OpenConnect+

- **Always-on client-side PFS request:** OpenConnect+ enables the PFS request in the OpenConnect engine for every VPN session created through the GUI. It is a global behavior, not a per-profile switch.
- **Encrypted profile backup and restore:** export and restore selected VPN profiles using AES-256-GCM authenticated encryption and PBKDF2-HMAC-SHA256 with 600,000 iterations. A passphrase of at least 8 characters is required; restore includes duplicate-profile handling.
- **Remember Password:** optionally store a server's login password for automatic sign-in on later connections. On Windows, the saved value is protected with Windows DPAPI and is tied to the current Windows user context.
- **Appearance modes:** choose System, Light, or Dark appearance.
- **Release update check:** check the project's GitHub Releases endpoint for a newer published version.

### Upstream functionality retained

OpenConnect+ is a fork, not a replacement VPN protocol implementation. It retains the upstream OpenConnect GUI architecture and supported functionality, including VPN profile management, authentication workflows, connection logs, and the protocol support provided by the bundled OpenConnect engine. Actual VPN compatibility depends on the server and its configuration.

## Downloads

> **OpenConnect+ 1.0.0 · Windows x64**
>
> The Installer and Portable packages are published in the stable
> [v1.0.0 release](https://github.com/ojooubeh/openconnect-plus/releases/tag/v1.0.0).
> The complete corresponding-source archive is published separately as seven
> parts; see the source release link below.

**Authenticode signing:** the Windows executables are not digitally signed. Windows may show an unknown-publisher or SmartScreen warning. Verify the SHA-256 checksum before running either package.

| Package | Description | Download and checksums |
|:--|:--|:--|
| **Windows Installer** | Guided setup and standard Windows uninstall support. | [Installer](https://github.com/ojooubeh/openconnect-plus/releases/latest/download/OpenConnect-Plus-Setup.exe) · [SHA-256](https://github.com/ojooubeh/openconnect-plus/releases/latest/download/OpenConnect-Plus-Setup.exe.sha256) · [SHA-512](https://github.com/ojooubeh/openconnect-plus/releases/latest/download/OpenConnect-Plus-Setup.exe.sha512) |
| **Portable ZIP** | Extract and run `openconnect-plus.exe`; no installer required. | [Portable](https://github.com/ojooubeh/openconnect-plus/releases/latest/download/OpenConnect-Plus-Portable.zip) · [SHA-256](https://github.com/ojooubeh/openconnect-plus/releases/latest/download/OpenConnect-Plus-Portable.zip.sha256) · [SHA-512](https://github.com/ojooubeh/openconnect-plus/releases/latest/download/OpenConnect-Plus-Portable.zip.sha512) |
| **Corresponding Source Bundle** | Exact GUI, Qt, OpenConnect and runtime dependency sources, build recipes and patches. | [Seven-part source release](https://github.com/ojooubeh/openconnect-plus/releases/tag/v1.0.0-source) |
| **Source code** | Source snapshot for the tagged version. | [GitHub source archive](https://github.com/ojooubeh/openconnect-plus/archive/refs/tags/v1.0.0.zip) |

### Reassemble and verify the corresponding-source archive (Windows)

Download all seven `.part01`–`.part07` files from the
[source release page](https://github.com/ojooubeh/openconnect-plus/releases/tag/v1.0.0-source)
into one folder. Open PowerShell in that folder and run:

```powershell
cmd /c copy /b OpenConnect-Plus-Corresponding-Source-v1.0.0.zip.part01+OpenConnect-Plus-Corresponding-Source-v1.0.0.zip.part02+OpenConnect-Plus-Corresponding-Source-v1.0.0.zip.part03+OpenConnect-Plus-Corresponding-Source-v1.0.0.zip.part04+OpenConnect-Plus-Corresponding-Source-v1.0.0.zip.part05+OpenConnect-Plus-Corresponding-Source-v1.0.0.zip.part06+OpenConnect-Plus-Corresponding-Source-v1.0.0.zip.part07 OpenConnect-Plus-Corresponding-Source-v1.0.0.zip
(Get-FileHash .\OpenConnect-Plus-Corresponding-Source-v1.0.0.zip -Algorithm SHA256).Hash
```

The expected SHA-256 is:

```
960B657C6854D4EDD3285EB8B60DA23F0461402D11ADA19DB45351020CD5DF57
```

User-specific VPN profiles, saved credentials and backup files are not included
in the repository, corresponding-source archive, Installer or Portable package.

The bundled Wintun 0.14.1 DLL is separately licensed under its official
prebuilt-binaries license. The complete binary package is not represented as
wholly OSI-approved open source.

The Windows Installer is not code-signed. Windows may show an unknown-publisher
or SmartScreen warning; verify its published SHA-256 or SHA-512 checksum before
running it.

- [All releases](https://github.com/ojooubeh/openconnect-plus/releases)
- [Source repository](https://github.com/ojooubeh/openconnect-plus)
- [Report an issue](https://github.com/ojooubeh/openconnect-plus/issues)

## Build from source (Windows)

The supported and release-tested build path uses **MSYS2 UCRT64**. Do not run the following commands in the plain MSYS or MINGW64 shell.

1. Install MSYS2 and update its package database.
2. Open the **MSYS2 UCRT64** shell.
3. Clone this repository and enter its root directory.
4. Build the OpenConnect 9.21 runtime and development archives:

   ```bash
   bash contrib/build_deps_mingw@msys2-v921.sh
   ```

5. Build and package OpenConnect+:

   ```bash
   bash contrib/build_mingw@msys2.sh
   ```

The dependency script creates local archives under `external/`; these generated files are intentionally not committed. It also downloads the pinned Wintun 0.14.1 archive and verifies its SHA-256 checksum before use.

For a manual CMake build, see [docs/build-openconnect-plus.md](docs/build-openconnect-plus.md).

## Base projects, acknowledgements, and credits

OpenConnect+ would not exist without the work of the upstream projects and their contributors. This fork does not claim authorship of their original code and is not an official release or endorsement by those projects.

- **OpenConnect GUI** — the graphical application this fork is derived from; upstream source and development: [GitLab: openconnect/openconnect-gui](https://gitlab.com/openconnect/openconnect-gui). The 1.6.2 source baseline is credited to the upstream project. Special thanks to **Nikos Mavrogiannopoulos** (author), **Ľubomír Carik** (maintainer, active 2016–2021), and all GUI contributors.
- **OpenConnect** — the VPN engine used by this application; project documentation and source: [OpenConnect](https://www.infradead.org/openconnect/). Thanks to **David Woodhouse** and all OpenConnect contributors and maintainers.
- **Qt** — the cross-platform application framework used by the GUI: [Qt Project](https://www.qt.io/) and [Qt source repositories](https://code.qt.io/). Thanks to the Qt developers and community.
- **Wintun** — the Windows tunnel component: [Wintun](https://www.wintun.net/). Thanks to **Jason A. Donenfeld** and the Wintun/WireGuard contributors. Important: the prebuilt `wintun.dll` from wintun.net is governed by a separate binary license, not the GPLv2 source license; it restricts modification and limits redistribution to stated conditions. It is therefore not an OSI-approved open-source binary. The current application source is public, but the current bundled binary set must not be described as wholly open source.
- **MSYS2 / MinGW-w64** — Windows build toolchain and package environment: [MSYS2](https://www.msys2.org/) and [MinGW-w64](https://www.mingw-w64.org/).
- **vpnc-scripts** — routing and DNS helper scripts used by OpenConnect: [vpnc-scripts](https://gitlab.com/openconnect/vpnc-scripts).

We also thank every upstream contributor whose work is preserved in this fork, including contributors not individually named here.

**AI development collaborator:** ChatGPT (OpenAI) contributed as an AI-assisted development collaborator for implementation support, code review, debugging, build/release engineering, and documentation. ChatGPT is an AI tool, not a human author or rights holder; project direction, final decisions, validation, ownership, and release responsibility remain with the human maintainer.

## Licensing and third-party components

The OpenConnect GUI-derived application code is licensed under **GNU GPL version 2 or (at your option) any later version**, as stated in the upstream source. The OpenConnect engine and bundled runtime components retain their own separate licenses; the top-level GUI license does not relicense those components.

Read these files before modifying or redistributing the project:

- [LICENSE.txt](LICENSE.txt) — GUI license text.
- [FORK-NOTICE.md](FORK-NOTICE.md) — fork provenance and changes.
- [THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt) — bundled component inventory and upstream pointers.
- [THIRD-PARTY-LICENSES/](THIRD-PARTY-LICENSES/) — third-party license texts available in this source tree.
- [RELEASE-LICENSE-CHECKLIST.md](RELEASE-LICENSE-CHECKLIST.md) — recorded source, Qt replacement, Wintun provenance, package, and release validation results.

The v1.0.0 release provides the corresponding-source bundle, build recipes, notices, and checksum files. Qt is dynamically linked; a modified Qt 6.12.1 QtCore DLL was successfully substituted and loaded in isolated installed, Installer, and Portable test copies. The official prebuilt Wintun DLL has a separate binary license and is not an OSI-approved open-source binary, so the complete binary aggregate is not described as wholly OSI-approved open source. See the release checklist and Qt relinking guide for the recorded test scope.

## Contributing and reporting issues

Please use the [GitHub issue tracker](https://github.com/ojooubeh/openconnect-plus/issues) for reproducible bug reports and feature requests. Include the OpenConnect+ version, Windows version, VPN protocol/server type where safe to disclose, and relevant sanitized logs. Never post passwords, private keys, authentication tokens, or sensitive VPN configuration.