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
- [x] Included vpnc-scripts, Qt Solutions, spdlog and Wintun source materials;
      the Wintun source archive contains the `wintun.h` permitted-API header,
      and the separate prebuilt-DLL license and README are retained.
- [x] Verified all 33 source-package archives with zstd integrity tests and
      verified the aggregate source ZIP structure and SHA-256/SHA-512 hashes.
- [x] Published the corresponding-source ZIP as seven GitHub release assets;
      verified all seven uploaded part sizes and SHA-256 digests against the
      local split files, and attached aggregate SHA-256/SHA-512 checksums.
- [x] Verified installer install/launch/uninstall and portable extract/launch
      smoke tests.
- [x] Published the complete corresponding-source archive in seven GitHub
      release assets and attached SHA-256/SHA-512 checksum sidecars.
- [x] Matched every uploaded part's GitHub SHA-256 digest to its local part.
- [x] Reassembled all seven published parts using the documented Windows
      `copy /b` command and verified the resulting 535,595,220-byte archive
      against the expected SHA-256 and SHA-512 hashes.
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

Verified Wintun 0.14.1 provenance for the prepared artifacts:
- Official archive SHA-256:
  `07C256185D6EE3652E09FA55C0B673E2624B565E02C4B9091C79CA7D2F24EF51`.
- Official AMD64 `wintun.dll` SHA-256:
  `E5DA8447DC2C320EDC0FC52FA01885C103DE8C118481F683643CACC3220DAFCE`.
- Every `wintun.dll` copy found in the build, portable staging, installer
  staging and OpenConnect dependency tree matched the official AMD64 DLL hash.
- OpenConnect 9.21's `wintun.c` resolves and calls the documented Wintun API
  entry points declared by `wintun.h`; no DLL modification was found.
- The separate prebuilt-binaries license and upstream notices are retained.

## Remaining checks before public binary release

- [ ] Complete an end-to-end replacement test using a modified, ABI-compatible
      Qt 6.12.1 build; verify that the application starts and functions with
      the replacement DLLs.
- [ ] Confirm the installer and portable package do not prevent users from
      replacing the Qt DLLs, and provide clear instructions for rebuilding,
      replacing and running the modified libraries.
- [x] Verify the exact Wintun DLL shipped in the prepared artifacts is the
      official, unmodified binary covered by its separate license, and that
      OpenConnect uses the permitted API.
- [x] Verified the installer and portable packages both contain the
      complete 111-file THIRD-PARTY-LICENSES tree and identical LICENSE.txt,
      FORK-NOTICE.md and THIRD-PARTY-NOTICES.txt content. The corresponding-
      source bundle is published alongside these package builds.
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
