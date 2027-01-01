# OpenConnect+ 1.0.0 — Windows build environment manifest

This manifest records the exact toolchain and pinned source inputs used for the
UCRT64 build tested on 2027-01-01. It is a reproducibility record, **not** a
complete corresponding-source package or a declaration that binary
redistribution obligations have been satisfied.

## Toolchain

- Host: Windows x64
- MSYS2 environment: UCRT64 (do not use the plain MSYS shell)
- GCC: 16.2.0-9
- CMake: 4.5.2-1
- GNU Make: 4.4.1-7
- NSIS: 3.13-3
- Qt base: 6.12.1-3
- Qt SCXML / StateMachine: 6.12.1-1

## OpenConnect engine

- Upstream repository: https://gitlab.com/openconnect/openconnect.git
- Upstream tag: `v9.21`
- Upstream commit: `8b702bf2dbaf11302ed98629214b1df5d50a12aa`
- Build patch: [openconnect-9.21-mingw-secure-api.patch](contrib/patches/openconnect-9.21-mingw-secure-api.patch)
- Reason for patch: MinGW-w64 14+ no longer ships the legacy
  `<sec_api/stdlib_s.h>` header; secure CRT declarations are available from
  `<stdlib.h>`. The dependency script applies the tracked patch after
  checking out the upstream tag and before running `autogen.sh`.

## OpenConnect runtime dependency packages

The following exact UCRT64 package versions were present when the engine
archives were built:

| Package | Version |
|:--|:--|
| gnutls | 3.8.14-5 |
| libidn2 | 2.3.8-5 |
| libunistring | 1.5-1 |
| nettle | 4.0-1 |
| gmp | 6.3.0-3 |
| p11-kit | 0.26.6-2 |
| libxml2 | 2.15.4-3 |
| zlib | 1.4-4 |
| lz4 | 1.12.0-1 |

## Qt 6.12.1 corresponding source and MSYS2 build recipes

The bundled Qt DLLs are dynamically linked. The exact source archives and
MSYS2 package recipes used for the installed package versions are:

| Component | MSYS2 package | Package recipe revision | Source archive SHA-256 |
|:--|:--|:--|:--|
| Qt Base | `mingw-w64-ucrt-x86_64-qt6-base 6.12.1-3` | [MSYS2/MINGW-packages @ 157876f](https://github.com/msys2/MINGW-packages/tree/157876f0515dd5e3fb037e8e665b8cc2b770c138/mingw-w64-qt6-base) | `4a24e0a497f0c7a269eee9174c7b8c2ae2bc75db9bd5e48548f0e4d44ae6ec38` |
| Qt SCXML / StateMachine | `mingw-w64-ucrt-x86_64-qt6-scxml 6.12.1-1` | [MSYS2/MINGW-packages @ 157876f](https://github.com/msys2/MINGW-packages/tree/157876f0515dd5e3fb037e8e665b8cc2b770c138/mingw-w64-qt6-scxml) | `957ac6a0fcaa4f539625e5dc9a50afbb967bb78b9abdeea56aa68d8940459215` |

Official source archives:

- [qtbase-everywhere-src-6.12.1.tar.xz](https://download.qt.io/official_releases/qt/6.12/6.12.1/submodules/qtbase-everywhere-src-6.12.1.tar.xz)
- [qtscxml-everywhere-src-6.12.1.tar.xz](https://download.qt.io/official_releases/qt/6.12/6.12.1/submodules/qtscxml-everywhere-src-6.12.1.tar.xz)

The pinned Qt Base recipe includes the exact MSYS2 patch set and build flags.
The SCXML recipe has no additional source patches. Both source packages were
generated with `makepkg-mingw --allsource` from these pinned recipes; the
archives contain the corresponding upstream source, PKGBUILD, .SRCINFO and
patches. The source packages are staged locally for the eventual release
asset `OpenConnect-Plus-Qt-Corresponding-Source-v1.0.0.zip`:

| Source package | Size (bytes) | SHA-256 |
|:--|--:|:--|
| `mingw-w64-qt6-base-6.12.1-3.src.tar.zst` | 51,522,884 | `4a24e0a497f0c7a269eee9174c7b8c2ae2bc75db9bd5e48548f0e4d44ae6ec38` |
| `mingw-w64-qt6-scxml-6.12.1-1.src.tar.zst` | 554,067 | `957ac6a0fcaa4f539625e5dc9a50afbb967bb78b9abdeea56aa68d8940459215` |

Combined ZIP size: 52,087,292 bytes.
Combined ZIP SHA-256:
`e6f6b97c08b84d89bbc41331e9f4299a9601d51fdb3ff0330538ee84b58ba009`.

The ZIP is staged locally. It is not a complete corresponding-source package by itself.

## GnuTLS corresponding source

- MSYS2 package: `mingw-w64-ucrt-x86_64-gnutls 3.8.14-5`
- Recipe revision: [MSYS2/MINGW-packages @ 157876f](https://github.com/msys2/MINGW-packages/tree/157876f0515dd5e3fb037e8e665b8cc2b770c138/mingw-w64-gnutls)
- Source package: `mingw-w64-gnutls-3.8.14-5.src.tar.zst`
- Size: 7,383,362 bytes
- SHA-256: `ba4219378553c70c3d9dc9026aa181d69440c4c132595506759a36c196f689ed`

The PKGBUILD source checksums were verified. Its OpenPGP signature check
was skipped because the signing key was unavailable in the build environment;
the signature file is included for independent verification.

## Corresponding source package

A complete source/build-input collection for the UCRT64 runtime is prepared as
`OpenConnect-Plus-Corresponding-Source-v1.0.0.zip`. It contains the project
source archive, Qt Base/SCXML source and recipes, 33 exact-version MSYS2
source packages, OpenConnect 9.21 source plus its MinGW patch, vpnc-scripts,
Qt Solutions, spdlog, and Wintun source plus the separate prebuilt-DLL license.
Package-level SHA-256 values and upstream source revisions are recorded in
[docs/SOURCE-PACKAGE-MANIFEST.md](docs/SOURCE-PACKAGE-MANIFEST.md).

The source bundle was integrity-tested locally: all 33 MSYS2 source packages
passed zstd checks, the aggregate ZIP passed its CRC test, and external
SHA-256/SHA-512 checksum files were generated. PGP signature verification was
skipped where the signing key was unavailable; the signature files remain
inside the source packages for independent verification. The bundle is
prepared locally and is not yet a published Release asset.

## Other pinned source inputs

| Component | Exact source |
|:--|:--|
| Qt Solutions (qtsingleapplication) | commit `777e95ba69952f11eaec0adfb0cb987fabcdecb3` |
| spdlog | tag `v1.13.0`, commit `7c02e204c92545f869e2f04edaab1f19fe8b19fd` |
| vpnc-scripts | commit `4ed41c21e3857f96ab935b45092bbb07c3ccd5be` |
| Wintun binary archive | version `0.14.1`, SHA-256 `07c256185d6ee3652e09fa55c0b673e2624b565e02c4b9091c79ca7d2f24ef51` |

Wintun is an independently licensed prebuilt component. Its binary license
must be reviewed separately; the archive hash only verifies the downloaded
file's integrity.

## Generated OpenConnect dependency archives

These archives are generated by
`contrib/build_deps_mingw@msys2-v921.sh` and are intentionally not committed
to the source repository:

| Archive | SHA-512 |
|:--|:--|
| `openconnect-v9.21_ucrt64.zip` | `2fc67c490733952ae3881299fc6d334ba75d20876afa3bdc76870e83c33391f69d48f9866cdb23aad1cb3e1f3b6ab29b0f933e7013355b4d028ed54720a22665` |
| `openconnect-devel-v9.21_ucrt64.zip` | `7416b5d776c4e3e5fb18bede6446372f7288c0babe9575ef67c231b8eeb171ec6dabccf059c3ea77cd4b88ad56a9d1ded0c747b6a712918df5df1cd97b2690c0` |

The generated package-version inventory is written beside the archives as
`openconnect-v9.21_ucrt64.txt`. SHA-512 files are emitted by the build script.

## Build commands

Run both commands from the repository root in the MSYS2 UCRT64 shell:

```bash
bash contrib/build_deps_mingw@msys2-v921.sh
BUILD_TYPE=Release bash contrib/build_mingw@msys2.sh
```

The tested installer is produced by CPack's NSIS generator. The portable
archive is produced by CPack's ZIP generator and then named
`OpenConnect-Plus-Portable.zip`.

## Candidate open-source TAP adapter path

OpenConnect 9.21's Windows tunnel implementation also recognizes the
`tap0901` TAP-Windows adapter component. This makes OpenVPN's TAP-Windows6
a possible replacement for the separately licensed Wintun prebuilt DLL:

- Upstream source: [OpenVPN/tap-windows6](https://github.com/OpenVPN/tap-windows6)
- Candidate release: [9.27.0](https://github.com/OpenVPN/tap-windows6/releases/tag/9.27.0)
- Source commit: `0cad8664c2a51832df61f2e1853b6da317d1c129`
- License: GPL-2.0 with the upstream WDK-code exception.

This is only a candidate, not the selected runtime. OpenConnect's TAP path
uses an already provisioned TAP adapter, while its Wintun path can create its
own adapter. Before replacing Wintun, the installer must provision and remove
the TAP adapter/driver safely, and the new path must pass install, uninstall,
connection, routing, DNS and reconnect tests on supported Windows versions.

## Licensing status

This manifest is a reproducibility record, not a legal clearance. A complete
release source bundle must include exact source archives, package recipes,
patches and build instructions for every redistributed component, including
LGPL/GPL runtime libraries. Qt replacement/relinking must be tested. The
prebuilt Wintun DLL remains separately licensed and is not OSI-approved
open-source software.
