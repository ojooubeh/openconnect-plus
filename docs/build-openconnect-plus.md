# Building OpenConnect+

## Windows build environment

The supported and release-tested build path for this fork is MSYS2 with the UCRT64 environment. Use the **UCRT64** shell, not the plain MSYS or MINGW64 shell.

1. Install MSYS2 and update its package database.
2. Open the **MSYS2 UCRT64** shell.
3. Clone or extract this repository and change to its root directory.
4. Build the OpenConnect 9.21 runtime and development archives:

```bash
bash contrib/build_deps_mingw@msys2-v921.sh
```

5. Build and package the OpenConnect+ GUI:

```bash
bash contrib/build_mingw@msys2.sh
```

The GUI build script defaults to OpenConnect 9.21. The dependency script produces the matching runtime and development archives under `external/`; those generated archives are intentionally excluded from Git.

## Manual CMake build

After the dependency archives have been generated, configure and build from the MSYS2 UCRT64 shell:

```bash
cmake -G "MinGW Makefiles" \
  -DCMAKE_BUILD_TYPE=Release \
  -Dopenconnect-TAG=v9.21 \
  -S . -B build-UCRT64/openconnect-plus

cmake --build build-MINGW64/openconnect-plus --config Release --parallel
cmake --build build-MINGW64/openconnect-plus --config Release --target package
```

## Release outputs

The CPack configuration creates a Windows NSIS installer and a ZIP package. The release process should publish the installer, the portable ZIP, and their SHA-512 checksum files under the matching Git tag (`v1.0.0`, `v1.0.1`, and so on).

The in-app update check follows the latest GitHub release URL. The Windows download link expects the installer asset to be named `OpenConnect-Plus-Setup.exe` and attached to the matching version tag.

## Notes

- Keep the upstream license and copyright notices intact. This fork is distributed under the upstream GPL-2.0-or-later terms.
- The PFS call is part of the GUI connection setup. It requests PFS for every new session; actual negotiation depends on server support and configuration.
- Do not commit generated build trees, dependency archives, installers, or private signing material.
