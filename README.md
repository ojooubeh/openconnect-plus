# OpenConnect+

**OpenConnect+** is a community-maintained fork of the OpenConnect GUI, based on upstream GUI 1.6.2 and the OpenConnect 9.21 engine.

This fork includes a refreshed application identity and icon, an independent Windows installation namespace, updated packaging, and **forced Perfect Forward Secrecy (PFS) for GUI-created VPN sessions**.

> PFS is requested by the client for every new session. The negotiated security properties still depend on the VPN server and its supported TLS configuration. This fork does not bypass certificate validation or make an unsupported server support PFS.

## Project links

- Source repository: https://github.com/ojooubeh/openconnect-plus
- Releases and Windows installer: https://github.com/ojooubeh/openconnect-plus/releases
- Issue tracker: https://github.com/ojooubeh/openconnect-plus/issues
- Upstream OpenConnect GUI: https://gitlab.com/openconnect/openconnect-gui
- OpenConnect engine: https://www.infradead.org/openconnect/

## Fork version

- OpenConnect+: 1.0.0
- Upstream GUI base: 1.6.2
- OpenConnect engine: 9.21
- Windows install directory: `C:\Program Files\OpenConnect-Plus`
- Executable: `openconnect-plus.exe`

## Licensing and attribution

This project is derived from the OpenConnect GUI and retains the upstream GNU General Public License, version 2 or (at your option) any later version. Preserve all original copyright and license notices. See `LICENSE.txt` and `FORK-NOTICE.md`.

## Building on Windows

The CMake project uses the OpenConnect development and runtime archives in `external/`. They are build inputs, not committed source files. For the first public release, the matching archives should be attached as release assets and downloaded into `external/` before configuring the build. See `docs/build-openconnect-plus.md` for the current Windows build environment and packaging notes.

---

## Upstream project documentation

The upstream project describes its goal as a simple graphical interface for enterprise VPN services. The original upstream README is preserved in README-UPSTREAM.md for historical context.

