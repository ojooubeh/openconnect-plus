# Release license-compliance checklist

This is a technical maintainer review, not legal advice or a legal opinion.
The application and its bundled components retain their individual licenses;
the aggregate binary must not be described as wholly OSI-approved open source.

## Corresponding source and privacy

- [x] Prepared the OpenConnect+ GUI source, generated-resource inputs,
      CMake/NSIS scripts, dependency-build scripts, notices and license texts.
- [x] Prepared exact OpenConnect 9.21 source and MinGW compatibility patch.
- [x] Prepared Qt Base 6.12.1-3 and Qt SCXML 6.12.1-1 source packages with
      their exact MSYS2 recipes and patches.
- [x] Prepared matching MSYS2 source packages for all 33 UCRT64 runtime
      packages, including LGPL/GPL-covered libraries and GCC runtime.
- [x] Included vpnc-scripts, Qt Solutions, spdlog and Wintun source materials.
- [x] Verified all 33 source-package archives with zstd integrity tests and
      verified the aggregate source ZIP structure and SHA-256/SHA-512 hashes.
- [x] Published the corresponding-source ZIP as seven GitHub release assets.
      All uploaded part sizes and GitHub SHA-256 digests match the local files.
- [x] Reassembled all seven published parts using the documented Windows
      `copy /b` command; the resulting 535,595,220-byte archive matches the
      expected SHA-256 and SHA-512 hashes.
- [x] Attached aggregate SHA-256 and SHA-512 checksum sidecars.
- [x] Inspected the corresponding-source ZIP for profile/configuration files
      and likely personal connection data; none were found in that inspection.
- [x] Inspected Installer and Portable staging trees for profile/configuration
      paths; only the expected Qt deployment configuration file was found.

PKGBUILD source SHA-256 checks passed. OpenPGP signature verification was
skipped where signing keys were unavailable; signature files are retained in
the source packages for independent verification.

## Qt LGPL replacement and corresponding source

- [x] Confirmed the executable imports Qt as separate DLLs, including
      Qt6Core, Qt6Gui, Qt6Network, Qt6Widgets and Qt6StateMachine.
- [x] Built a modified Qt 6.12.1 QtCore DLL from the corresponding source
      using the MSYS2 UCRT64 toolchain. The test changed the qVersion() return
      string to `6.12.1-ocplus-relink-test`; the exported API and ABI were
      unchanged, while the reported version string intentionally carried the
      test marker.
- [x] Verified the marker in the compiled object file and the final Qt6Core
      DLL string table.
- [x] Replaced Qt6Core.dll in an isolated installed-app copy, a clean Portable
      extraction and a fresh Installer installation. OpenConnect+ remained
      running in all three tests, and each process module list confirmed that
      the exact modified DLL was loaded from its application directory.
- [x] Confirmed the installer and portable deployment do not prevent replacing
      the Qt DLL; the fresh temporary installation was successfully removed.
- [x] Documented the source provenance, build recipes, replacement procedure
      and the scope/limits of the test in docs/LGPL-RELINKING.md.

The replacement test covers QtCore in both package formats; the other Qt
modules were not independently rebuilt and substituted in this test. They
remain dynamically deployed beside the executable and must be replaced with
ABI-compatible modules from the same Qt build when users modify them.

Exact Qt packages:
- mingw-w64-ucrt-x86_64-qt6-base 6.12.1-3
- mingw-w64-ucrt-x86_64-qt6-scxml 6.12.1-1

## Wintun redistribution scope

The official Wintun prebuilt-binaries license grants redistribution when the
unmodified DLL is distributed alongside other software that uses it only via
the permitted API in the accompanying wintun.h. The separate Wintun license
and notices are included. The binary must not be modified or represented as
GPL-licensed or OSI-approved open-source software.

Verified Wintun 0.14.1 provenance:
- Official archive SHA-256:
  `07C256185D6EE3652E09FA55C0B673E2624B565E02C4B9091C79CA7D2F24EF51`.
- Official AMD64 wintun.dll SHA-256:
  `E5DA8447DC2C320EDC0FC52FA01885C103DE8C118481F683643CACC3220DAFCE`.
- Every wintun.dll copy found in the build, portable staging, installer
  staging and OpenConnect dependency tree matched the official AMD64 hash.
- OpenConnect 9.21's wintun.c resolves and calls the documented API entry
  points declared by wintun.h.
- The included Wintun LICENSE.txt and README.md match the official 0.14.1
  distribution files.

## Installer and Portable package checks

- [x] Installer silent install, launch, uninstall and file-presence smoke tests.
- [x] Portable extraction and launch smoke tests.
- [x] Both package formats contain the same 111-file THIRD-PARTY-LICENSES tree.
- [x] LICENSE.txt, FORK-NOTICE.md and THIRD-PARTY-NOTICES.txt are identical
      between Installer and Portable staging.
- [x] Installer and Portable SHA-256 and SHA-512 sidecars match their current
      artifacts.
- [x] Inspected the Portable ZIP and a clean installed program directory for
      profile/backup files and likely personal VPN connection data; no such
      files or matching content were found. The only config-like file was
      Qt's runtime `qt.conf`, not a VPN profile.
- [x] Published the stable `v1.0.0` GitHub release with Installer, Portable ZIP
      and all four checksum sidecars; uploaded asset sizes and SHA-256 digests
      match the local release files.
- [x] Published the corresponding-source bundle separately as seven verified
      parts with aggregate SHA-256 and SHA-512 checksum sidecars.

## Final technical review

- [x] Reviewed the GUI GPL license, OpenConnect and runtime dependency
      licenses, Qt LGPL source/replacement provisions, and the separate
      Wintun prebuilt-binary license against the prepared artifacts.
- [x] Confirmed the complete corresponding-source bundle and notices are
      publicly available with verified checksums.
- [x] Confirmed that the binary package is an aggregate of separately
      licensed components, not a single wholly OSI-approved open-source work.

This review records the technical checks performed for this release. It is not
a legal opinion and does not guarantee that every interpretation of every
third-party license has been independently approved by legal counsel.
