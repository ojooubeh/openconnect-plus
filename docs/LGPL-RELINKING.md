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
DLLs. An administrator can replace them after installation with ABI-compatible
modified Qt 6.12.1 DLLs. The application must be restarted after replacement.
Keep a backup of the original DLLs before testing.

This establishes a replaceable shared-library arrangement at the packaging
level. It does **not** by itself prove that every LGPL condition has been met;
the matching source, package recipes, notices and user rights must still be
provided.

## Exact corresponding source

The build used these packages:

- `mingw-w64-ucrt-x86_64-qt6-base 6.12.1-3`
- `mingw-w64-ucrt-x86_64-qt6-scxml 6.12.1-1`

Their exact MSYS2 build recipes, source URLs and SHA-256 hashes are recorded
in [BUILD-ENVIRONMENT-MANIFEST.md](../BUILD-ENVIRONMENT-MANIFEST.md).

- [Qt Base PKGBUILD and patch set at the recorded MSYS2 commit](https://github.com/msys2/MINGW-packages/tree/a18513af3d88d8b101c32af88beb7c56cb555741/mingw-w64-qt6-base)
- [Qt SCXML PKGBUILD at the recorded MSYS2 commit](https://github.com/msys2/MINGW-packages/tree/b5d37cf5cd29a20007047ce305b9e67582309c50/mingw-w64-qt6-scxml)
- [Official Qt Base 6.12.1 source archive](https://download.qt.io/official_releases/qt/6.12/6.12.1/submodules/qtbase-everywhere-src-6.12.1.tar.xz)
- [Official Qt SCXML 6.12.1 source archive](https://download.qt.io/official_releases/qt/6.12/6.12.1/submodules/qtscxml-everywhere-src-6.12.1.tar.xz)

The PKGBUILD recipes include the exact patches and build configuration used
by MSYS2. Use the UCRT64 toolchain and the recorded package dependencies when
rebuilding.

## Replacement procedure

1. Install OpenConnect+ normally.
2. Close OpenConnect+ completely.
3. Back up the Qt DLLs in the application installation directory.
4. Replace the relevant Qt DLLs with compatible DLLs built from the modified
   Qt 6.12.1 source.
5. Start OpenConnect+ and verify that it loads and works with the modified
   libraries.

The project has verified that the executable uses separate Qt DLL imports,
but a full end-to-end test using a user-modified Qt build has not yet been
performed. Do not mark the Qt relinking/replacement obligation complete until
that test and the final legal review have been completed.
