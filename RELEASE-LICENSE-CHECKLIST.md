[Reading 60 lines from start (total: 60 lines, 0 remaining)]

# Release license-compliance checklist

This checklist is a maintainer aid, not legal advice or a certification of
compliance. Do not publish a binary release until every applicable item below
has been verified against the exact release artifacts.

## Completed in the public source release

- [x] Published the exact OpenConnect+ GUI source, including modified files,
      generated-resource inputs, CMake/NSIS scripts, dependency-build scripts,
      notices and license inventory. The public source is tagged as
      `v1.0.0` in https://github.com/ojooubeh/openconnect-plus/tree/v1.0.0.
- [x] Replaced the inherited About attribution with an OpenConnect+ fork
      attribution; upstream authorship and copyright notices remain intact.
- [x] Separated the GUI license from the OpenConnect engine and other runtime
      component licenses in the in-app License information dialog.
- [x] Added THIRD-PARTY-NOTICES.txt with the package inventory, versions,
      license metadata and upstream source pointers.
- [x] Added available license texts under THIRD-PARTY-LICENSES/.
- [x] Added the Third-party notices action in the License information dialog.
- [x] Added license notices and texts to the Windows installer payload.
- [x] Rebuilt the tagged source and confirmed the application compiles.
- [x] Aligned the reproducible Windows build path with the actual MSYS2 UCRT64 toolchain and pinned the Qt Solutions source revision.
- [x] Rebuilt OpenConnect 9.21 from its exact upstream tag with the documented MinGW-w64 secure-CRT compatibility patch; the UCRT64 dependency and GUI build scripts completed successfully.
- [x] Ran an isolated installer install/launch/uninstall smoke test and a separate portable ZIP extract/launch smoke test using the UCRT64 build outputs.
- [x] Recorded exact UCRT64 package versions, external archive hashes and pinned source revisions in `BUILD-ENVIRONMENT-MANIFEST.md`.
- [x] Extracted the portable ZIP in an isolated directory and confirmed the
      application launches. This is a smoke test, not a VPN protocol test.

## Must be completed before public binary release

- [ ] Provide the exact corresponding source and build scripts for the bundled
      OpenConnect 9.21 engine and every LGPL-covered runtime component, or use
      a valid written offer that satisfies the relevant license terms.
- [ ] In particular, provide the exact Qt 6.12.1 source for qt6-base and
      qt6-scxml/StateMachine, including the MSYS2 build patches/configuration
      used. Confirm users can replace the dynamically linked Qt DLLs with
      compatible modified builds and that the installer does not prevent this.
- [ ] Provide matching source/build material for GnuTLS, GMP, Nettle,
      libiconv, libidn2, libunistring and any other LGPL-covered shared
      libraries in the installed DLL inventory.
- [ ] Confirm the source package for each transitive runtime library matches
      the exact package version and patch level recorded in the build manifest.
- [ ] Confirm that the exact Wintun prebuilt-DLL license permits the planned
      distribution. The license restricts modification and conditions
      redistribution; retain its separate terms and do not infer that the
      GPLv2 source license applies to the prebuilt DLL.
- [ ] If the product is advertised as wholly open source, replace the
      prebuilt Wintun DLL with a suitable open-source alternative or clearly
      narrow the claim to the OpenConnect+ application source. The official
      prebuilt DLL is not OSI-approved open-source software.
- [ ] Evaluate the TAP-Windows6 path before deciding how to remove Wintun:
      OpenConnect 9.21 already contains TAP-Windows support (`tun-win32.c`),
      and OpenVPN publishes TAP-Windows6 source under GPLv2 with a WDK
      exception. Verify the signed driver package, adapter provisioning,
      installation/uninstallation, and real VPN connectivity before switching.
      Do not remove Wintun from release builds until the replacement passes
      those tests. The current 9.27.0 source tag is pinned in the build
      manifest; do not ship a driver binary until its matching signed package
      and source archive are verified.
- [x] Include the exact vpnc-scripts source commit and its GPL-2.0-or-later
      notices in the corresponding-source bundle and project source tree.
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

[executed on device: Evenfall (7c4b5a15-9b45-4f06-81c2-48ee3e2ee67d)]