# Qt LGPL source and replacement guide

This guide records the Qt source provenance and the practical DLL replacement
model for OpenConnect+ 1.0.0. It is technical documentation, not a legal
opinion or a certification of LGPL compliance.

## How the application links to Qt

The Windows executable imports Qt modules as separate DLLs, including
`Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Network.dll`, `Qt6Widgets.dll` and
`Qt6StateMachine.dll`. They are deployed beside `openconnect-plus.exe`;
the application does not statically link these Qt modules.

The installer does not apply a code signature or an integrity check to those
DLLs. They can be replaced by ABI-compatible modified Qt 6.12.1 DLLs when the
user has write permission to the installation directory (typically
administrator permission for a per-machine installation). The application
must be restarted after replacement. Keep backups of the original DLLs.

## Replacement test performed

A modified Qt 6.12.1 `Qt6Core.dll` was built from the corresponding Qt source
using the MSYS2 UCRT64 toolchain. The test build added a harmless exported
marker symbol without changing the existing Qt API or the reported Qt version.
The marker was confirmed in the object file and the DLL export table.

The modified `Qt6Core.dll` was then substituted into:
- a clean temporary installation created from the Windows Installer; and
- a clean extraction of the Portable ZIP.

In both cases, OpenConnect+ started successfully, remained running during the
smoke test, and the process module list confirmed that `Qt6Core.dll` was
loaded from the replacement application directory. The test used the modified
QtCore DLL while the other shipped Qt modules remained unchanged.

This is an end-to-end test of the replacement mechanism for QtCore in both
package formats. It is not a claim that every Qt module was independently
rebuilt and substituted as part of this test. The same dynamic-link deployment
layout applies to the other listed Qt modules.

## Exact corresponding source

The build used these packages:

- `mingw-w64-ucrt-x86_64-qt6-base 6.12.1-3`
- `mingw-w64-ucrt-x86_64-qt6-scxml 6.12.1-1`

Their exact MSYS2 build recipes, source URLs and SHA-256 hashes are recorded
in [BUILD-ENVIRONMENT-MANIFEST.md](../BUILD-ENVIRONMENT-MANIFEST.md).

- [Qt Base PKGBUILD and patch set at the recorded MSYS2 commit](https://github.com/msys2/MINGW-packages/tree/157876f0515dd5e3fb037e8e665b8cc2b770c138/mingw-w64-qt6-base)
- [Qt SCXML PKGBUILD at the recorded MSYS2 commit](https://github.com/msys2/MINGW-packages/tree/157876f0515dd5e3fb037e8e665b8cc2b770c138/mingw-w64-qt6-scxml)
- [Official Qt Base 6.12.1 source archive](https://download.qt.io/official_releases/qt/6.12/6.12.1/submodules/qtbase-everywhere-src-6.12.1.tar.xz)
- [Official Qt SCXML 6.12.1 source archive](https://download.qt.io/official_releases/qt/6.12/6.12.1/submodules/qtscxml-everywhere-src-6.12.1.tar.xz)

The PKGBUILD recipes include the exact patches and build configuration used
by MSYS2. Use the UCRT64 toolchain and the recorded package dependencies when
rebuilding.

## Replacement procedure

1. Install OpenConnect+ normally.
2. Close OpenConnect+ completely and confirm that no process remains.
3. Back up the Qt DLLs in the application installation directory.
4. Build ABI-compatible Qt 6.12.1 DLLs from the corresponding source, applying
   the desired Qt changes.
5. Replace the relevant Qt DLLs in the application directory. Preserve the
   matching Qt plugins and module versions.
6. Start OpenConnect+ and verify that it loads and works with the modified
   libraries.

The test above confirms that the installer and portable layouts permit a
modified QtCore DLL to be loaded. Users rebuilding other Qt modules must keep
the Qt version, compiler ABI, build configuration and plugin set compatible.
The matching Qt source, recipes, patches, notices and dependency information
are provided in the corresponding-source bundle.

This technical test does not replace a release-specific legal review or
constitute legal advice.
