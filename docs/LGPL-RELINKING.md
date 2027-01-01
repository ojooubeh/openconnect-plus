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

## Exact corresponding source

The build used these packages:

- `mingw-w64-ucrt-x86_64-qt6-base 6.12.1-3`
- `mingw-w64-ucrt-x86_64-qt6-scxml 6.12.1-1`

Their exact MSYS2 build recipes, source URLs and SHA-256 hashes are recorded
in [BUILD-ENVIRONMENT-MANIFEST.md](../BUILD-ENVIRONMENT-MANIFEST.md). The
corresponding-source release contains the Qt source archives, package recipes
and patches.

- [Qt Base PKGBUILD and patch set at the recorded MSYS2 commit](https://github.com/msys2/MINGW-packages/tree/157876f0515dd5e3fb037e8e665b8cc2b770c138/mingw-w64-qt6-base)
- [Qt SCXML PKGBUILD at the recorded MSYS2 commit](https://github.com/msys2/MINGW-packages/tree/157876f0515dd5e3fb037e8e665b8cc2b770c138/mingw-w64-qt6-scxml)
- [Official Qt Base 6.12.1 source archive](https://download.qt.io/official_releases/qt/6.12/6.12.1/submodules/qtbase-everywhere-src-6.12.1.tar.xz)
- [Official Qt SCXML 6.12.1 source archive](https://download.qt.io/official_releases/qt/6.12/6.12.1/submodules/qtscxml-everywhere-src-6.12.1.tar.xz)

The PKGBUILD recipes include the exact patches and build configuration used
by MSYS2. Use the UCRT64 toolchain and the recorded package dependencies when
rebuilding. From the extracted Qt Base package recipe directory, build with
`makepkg-mingw -s`; build the Qt SCXML package from its corresponding recipe
directory as well. Review the package build output and dependency list rather
than mixing DLLs from different Qt versions, architectures or compiler ABIs.

## DLL replacement procedure

1. Build the modified Qt 6.12.1 modules with the corresponding MSYS2 UCRT64
   recipes and dependencies.
2. Install OpenConnect+ normally, or extract the Portable ZIP.
3. Close OpenConnect+ completely.
4. Back up the Qt DLLs beside `openconnect-plus.exe`.
5. Replace the relevant Qt DLLs with ABI-compatible DLLs built from the
   modified Qt 6.12.1 source. Preserve the deployed filenames and keep the
   modules mutually compatible.
6. Start OpenConnect+ and verify that it loads and works with the modified
   libraries. If it does not, close the application and restore the backups.

The application has been tested with a modified Qt 6.12.1 `Qt6Core.dll`
built from the corresponding source and package configuration. The test
changed the runtime version marker to
`6.12.1-ocplus-relink-test`, then replaced `Qt6Core.dll` in isolated copies
of the installed application, the extracted Portable package, and a fresh
installation produced by the Windows installer. OpenConnect+ remained running
with the modified DLL in all three tests; the temporary installer test was
also successfully uninstalled.

This verifies that the installer and portable layout do not prevent DLL
replacement and that the application runs with a modified Qt Core library.
The other Qt DLLs are also deployed as separate shared libraries, but this
test did not rebuild and replace every Qt module simultaneously. Users
modifying additional Qt modules should rebuild the matching module set from
the corresponding source recipes and replace the related DLLs consistently.

This technical test is evidence of a replaceable shared-library arrangement;
it does **not** by itself certify that every LGPL condition or every
third-party distribution obligation has been met. The matching source,
package recipes, notices and user rights must still be provided for each
binary release.
