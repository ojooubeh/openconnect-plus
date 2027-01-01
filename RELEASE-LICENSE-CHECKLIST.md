# Release license-compliance checklist

This checklist is a maintainer aid, not legal advice or a certification of
compliance. Do not publish a binary release until every applicable item below
has been verified against the exact release artifacts.

## Completed source preparation

- [x] Published the OpenConnect+ GUI source, including modified files,
      generated-resource inputs, CMake/NSIS scripts, dependency-build scripts,
      notices and license inventory.
- [x] Separated the GUI license from the OpenConnect engine and other runtime
      component licenses in the in-app License information dialog.
- [x] Added third-party package inventory, license metadata and available
      license texts.
- [x] Aligned the reproducible Windows build path with the actual MSYS2 UCRT64
      toolchain and pinned Qt Solutions source revision.
- [x] Prepared the exact OpenConnect 9.21 source, MinGW compatibility patch,
      and dependency-build script.
- [x] Prepared Qt Base 6.12.1-3 and Qt SCXML 6.12.1-1 corresponding-source
      packages with their exact MSYS2 recipes and patches.
- [x] Prepared matching MSYS2 source packages for all 33 UCRT64 runtime
      packages, including the LGPL/GPL-covered libraries and GCC runtime.
- [x] Matched package versions against the UCRT64 package inventory.
      Historical package recipes are pinned separately where the installed
      version predates the current recipe (CRT/winpthreads and libpng).
- [x] Included the exact vpnc-scripts source commit, Qt Solutions source,
      spdlog source, and Wintun source plus its separate binary license/README.
- [x] Verified all 33 source-package archives with zstd integrity tests and
      verified the aggregate source ZIP structure and SHA-256/SHA-512 hashes.
- [x] Verified isolated installer install/launch/uninstall and portable
      extract/launch smoke tests.

The corresponding-source bundle is prepared locally but is not yet a published
GitHub Release asset. PKGBUILD source SHA-256 checks passed. OpenPGP signature
verification was skipped where signing keys were unavailable; signature files
are retained inside the source packages for independent verification.

## Must be completed before public binary release

- [ ] Confirm users can replace the dynamically linked Qt DLLs with compatible
      modified builds, and test that the installer does not prevent this.
- [ ] Provide a tested, user-accessible Qt replacement/relinking procedure
      for the exact shipped Qt 6.12.1 DLL set.
- [ ] Confirm the exact Wintun prebuilt-DLL license permits the planned
      distribution. Retain its separate terms; do not infer that the GPLv2
      source license applies to the prebuilt DLL.
- [ ] If the product is advertised as wholly open source, replace the
      prebuilt Wintun DLL with a suitable open-source alternative. The official
      prebuilt DLL is not OSI-approved open-source software.
- [ ] Evaluate TAP-Windows6 as a replacement for Wintun. Verify the signed
      driver package, adapter provisioning, installation/uninstallation,
      routing, DNS, reconnect and real VPN connectivity before switching.
- [ ] Verify the final installer and portable archive contain the complete
      notice/license set, then publish the corresponding-source bundle beside
      them so users can obtain the exact source.
- [ ] Have the final distribution model reviewed for compliance with GPL,
      LGPL and Qt's applicable licensing/relinking requirements.

## Important scope note

The installed package is a collection of separately licensed works. The
top-level LICENSE.txt is the GPL version 2 text for the GUI source; it does not
replace the LGPL and other component licenses. THIRD-PARTY-NOTICES.txt is an
inventory and license pointer, not a substitute for corresponding source code
or a valid source-code offer.

Do not describe the installer as fully license-cleared until the release
blockers above have been closed and verified.
