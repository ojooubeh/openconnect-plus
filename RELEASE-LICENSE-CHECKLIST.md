# Release license-compliance checklist

This checklist is a maintainer aid, not legal advice or a certification of
compliance. Verify every applicable item against the exact release artifacts.

## Completed source preparation and package checks

- [x] Prepared the OpenConnect+ GUI source, generated-resource inputs,
      CMake/NSIS scripts, dependency-build scripts, notices and license texts.
- [x] Separated the GUI license from the OpenConnect engine and other runtime
      component licenses in the in-app License information dialog.
- [x] Added third-party package inventory, license metadata and available
      license texts.
- [x] Aligned the Windows build path with MSYS2 UCRT64 and pinned Qt Solutions.
- [x] Prepared exact OpenConnect 9.21 source, MinGW compatibility patch and
      dependency-build script.
- [x] Prepared Qt Base 6.12.1-3 and Qt SCXML 6.12.1-1 source packages with
      their exact MSYS2 recipes and patches.
- [x] Prepared matching MSYS2 source packages for all 33 UCRT64 runtime
      packages, including LGPL/GPL-covered libraries and GCC runtime.
- [x] Matched package versions against the UCRT64 package inventory, with
      historical recipes pinned where needed for the installed versions.
- [x] Included vpnc-scripts, Qt Solutions, spdlog and Wintun source materials.
- [x] Verified all 33 source-package archives with zstd integrity tests and
      verified the aggregate source ZIP structure and SHA-256/SHA-512 hashes.
- [x] Verified installer install/launch/uninstall and portable extract/launch
      smoke tests.
- [x] Inspected the corresponding-source ZIP for profile/configuration files
      and likely personal connection data; no such entries or matching content
      were found in the inspected archive.

PKGBUILD source SHA-256 checks passed. OpenPGP signature verification was
skipped where signing keys were unavailable; signature files are retained in
the source packages for independent verification.

## Wintun redistribution scope

The official Wintun prebuilt-binaries license grants redistribution when the
unmodified DLL is distributed alongside other software that uses it only via
the permitted API in the accompanying wintun.h. The application must retain
the separate Wintun license and notices, and must not modify the DLL or imply
that the prebuilt binary is GPL-licensed or OSI-approved open-source software.
Before binary publication, verify that the exact bundled DLL is the official,
unmodified release and that the application uses only the permitted API.

The current project may be described as open-source application source with a
separately licensed Wintun binary component; do not describe the complete
binary bundle as wholly OSI-approved open source.

## Remaining checks before public binary release

- [ ] Complete an end-to-end replacement test using a modified, ABI-compatible
      Qt 6.12.1 build; verify that the application starts and functions with
      the replacement DLLs.
- [ ] Confirm the installer and portable package do not prevent users from
      replacing the Qt DLLs, and provide clear instructions for rebuilding,
      replacing and running the modified libraries.
- [ ] Verify the exact Wintun DLL shipped in each artifact is the official,
      unmodified binary covered by the included separate license, and that
      usage is limited to the permitted API.
- [ ] Verify the final installer and portable archive contain the complete
      notice/license set and provide the exact corresponding-source bundle
      alongside them.
- [ ] Complete a final artifact-specific review of GPL, LGPL, Qt and all
      third-party license obligations before describing the binary release
      as cleared for distribution.

## Important scope note

The installed package is an aggregate of separately licensed works. The
top-level LICENSE.txt applies to the GUI source; it does not replace the LGPL
and other component licenses. THIRD-PARTY-NOTICES.txt is an inventory and
license pointer, not a substitute for corresponding source code or a valid
source-code offer.

Do not describe the binary release as fully license-cleared until the
remaining checks above have been completed and verified.
