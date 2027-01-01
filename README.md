<p align="center">
  <img src="README-assets/openconnect-plus-icon.png" width="176" alt="OpenConnect+ application icon">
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
- [Contributing](#contributing-and-reporting-issues)

## Overview

**OpenConnect+** is a Windows-focused, community-maintained fork of **[OpenConnect GUI](https://gitlab.com/openconnect/openconnect-gui)**. It uses the upstream GUI **1.6.2** source baseline and the **OpenConnect 9.21** VPN engine.

OpenConnect+ keeps the upstream project's purpose—a straightforward graphical client for enterprise SSL VPNs—while adding a distinct product identity, Windows packaging changes, profile backup/restore, appearance options, and a client-side request to enable Perfect Forward Secrecy (PFS) for every GUI-created VPN session.

> **PFS note:** OpenConnect+ explicitly requests PFS from the OpenConnect engine for each new session. The final negotiated cipher suite and security properties remain dependent on the VPN server and its configuration. This setting cannot force a server to support PFS, and it does not bypass certificate validation.

## Project status

- Fork version: **1.0.0**
- Upstream GUI baseline: **OpenConnect GUI 1.6.2**
- VPN engine: **OpenConnect 9.21**
- Target platform: **Windows x64 (MSYS2/MinGW-w64 build)**
- Application executable: `openconnect-plus.exe`
- Default installation directory: `C:\\Program Files\\OpenConnect-Plus`

The source tree builds successfully in the maintainer's Windows/MSYS2 environment. The installer and ZIP package have passed isolated installation/extraction and launch smoke tests. A live VPN connection and server-side PFS negotiation have **not** been independently verified against a test server. Automated CTest tests are not currently defined.

Prebuilt binary publication is intentionally gated on completing the corresponding-source and redistribution/relinking checks listed in [RELEASE-LICENSE-CHECKLIST.md](RELEASE-LICENSE-CHECKLIST.md). Do not treat the presence of a license inventory as proof that every binary redistribution obligation is already satisfied.

## Features

### Fork-specific features and changes

- **Forced client-side PFS request:** the application enables PFS in the OpenConnect engine for each GUI-created VPN session; it is not a per-profile toggle.
- **Profile backup and restore:** export and restore selected VPN profiles using AES-256-GCM authenticated encryption and PBKDF2-HMAC-SHA256 (600,000 iterations). A passphrase of at least 8 characters is required. Restore supports duplicate-profile handling.
- **Independent product identity:** OpenConnect+ application name, executable, icon, About attribution, release endpoints, and Windows installation namespace.
- **Updated application icon:** a redesigned lock-based application icon with a contrasting outline for improved visibility on light and dark backgrounds. Existing connection-state icons are retained.
- **Appearance modes:** System, Light, and Dark.
- **Authentication dialog improvements:** customized authentication prompts and a Remember Password option.
- **Profile data preservation:** profile group names are stored and restored independently of batch/password-storage settings.
- **Safer dialog handling:** confirmation dialogs only accept an explicit affirmative action; closing or pressing Escape is not treated as acceptance.
- **Temporary-file error handling:** certificate/key operations now report temporary-file creation/open failures instead of continuing with an invalid file.
- **Update and release integration:** update checks and support links point to the OpenConnect+ GitHub repository.
- **Windows packaging adjustments:** independent install paths and product naming, NSIS installer, and an extractable ZIP package.

### Upstream functionality retained

OpenConnect+ is a fork, not a replacement VPN protocol implementation. It retains the upstream OpenConnect GUI architecture and supported functionality, including VPN profile management, authentication workflows, connection logs, and the protocol support provided by the bundled OpenConnect engine. Actual VPN compatibility depends on the server and its configuration.

## Downloads

<blockquote>
  <strong>Windows x64 · OpenConnect+ 1.0.0</strong><br>
  Choose the package that suits your installation. Binary assets will become downloadable after the release compliance review is complete and the official GitHub Release is published.
</blockquote>

| Package | Description | Download |
|:--|:--|:--:|
| **Windows Installer** | Guided setup and standard Windows uninstall support. | [<img src="https://img.shields.io/badge/Download-Installer-2f6f8f?style=for-the-badge" alt="Download Installer">](https://github.com/ojooubeh/openconnect-plus/releases/latest/download/OpenConnect-Plus-Setup.exe) |
| **Portable ZIP** | Extract and run `openconnect-plus.exe`; no installer required. | [<img src="https://img.shields.io/badge/Download-Portable-2f6f8f?style=for-the-badge" alt="Download Portable ZIP">](https://github.com/ojooubeh/openconnect-plus/releases/latest/download/OpenConnect-Plus-Portable.zip) |
| **Source code** | Source snapshot for the current tagged version. | [<img src="https://img.shields.io/badge/Download-Source-536878?style=for-the-badge" alt="Download source">](https://github.com/ojooubeh/openconnect-plus/archive/refs/tags/v1.0.0.zip) |

**Checksums:** SHA-512 checksum files will be attached beside each binary in the corresponding GitHub Release.

> **Release status:** The source repository is public, but the installer and portable archive are not published yet. The direct binary links above will work only after the compliant release assets have been uploaded. See the [release compliance checklist](RELEASE-LICENSE-CHECKLIST.md) for the remaining requirements.

- [All releases](https://github.com/ojooubeh/openconnect-plus/releases)
- [Source repository](https://github.com/ojooubeh/openconnect-plus)
- [Report an issue](https://github.com/ojooubeh/openconnect-plus/issues)

## Build from source (Windows)

The supported build path uses **MSYS2 MINGW64**. Do not run the following commands in the plain MSYS shell.

1. Install MSYS2 and update its package database.
2. Open the **MSYS2 MinGW x64** shell.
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

## Licensing and third-party components

The OpenConnect GUI-derived application code is licensed under **GNU GPL version 2 or (at your option) any later version**, as stated in the upstream source. The OpenConnect engine and bundled runtime components retain their own separate licenses; the top-level GUI license does not relicense those components.

Read these files before modifying or redistributing the project:

- [LICENSE.txt](LICENSE.txt) — GUI license text.
- [FORK-NOTICE.md](FORK-NOTICE.md) — fork provenance and changes.
- [THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt) — bundled component inventory and upstream pointers.
- [THIRD-PARTY-LICENSES/](THIRD-PARTY-LICENSES/) — third-party license texts available in this source tree.
- [RELEASE-LICENSE-CHECKLIST.md](RELEASE-LICENSE-CHECKLIST.md) — outstanding source, relinking, and binary redistribution checks.

The exact corresponding source/build materials for all bundled LGPL-covered runtime components and the Qt replacement/relinking mechanism must be verified for each binary release. The official prebuilt Wintun DLL also has a separate restrictive binary license and is not an OSI-approved open-source binary; a distribution advertised as wholly open source needs a different Wintun strategy. A source-only repository publication does not by itself certify a binary package as compliant.

## Contributing and reporting issues

Please use the [GitHub issue tracker](https://github.com/ojooubeh/openconnect-plus/issues) for reproducible bug reports and feature requests. Include the OpenConnect+ version, Windows version, VPN protocol/server type where safe to disclose, and relevant sanitized logs. Never post passwords, private keys, authentication tokens, or sensitive VPN configuration.