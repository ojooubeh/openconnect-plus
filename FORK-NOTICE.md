# OpenConnect+ fork notice

OpenConnect+ is a modified derivative of the OpenConnect GUI project.

- Upstream project: https://gitlab.com/openconnect/openconnect-gui
- Upstream GUI baseline used for this release: 1.6.2
- OpenConnect engine baseline: 9.21
- Fork version: 1.0.0
- Fork repository: https://github.com/ojooubeh/openconnect-plus

## Fork-specific changes

- Independent product identity, executable name, installer name, and Windows installation directory.
- New OpenConnect+ application icon; original connection-state icons remain unchanged.
- OpenConnect 9.21 integration.
- PFS is explicitly enabled on each GUI-created VPN session using the OpenConnect API.
- Optional per-server password retention for automatic sign-in on subsequent connections.
- Encrypted profile backup and restore with AES-256-GCM and PBKDF2-HMAC-SHA256.
- System, Light and Dark appearance modes.
- GitHub Releases update check.
- Release and update-check URLs are configured for this GitHub fork.
- Additional Windows packaging and build adjustments.

## License

The upstream GUI code is distributed under the GNU General Public License, version 2 or (at your option) any later version. The same license applies to this derivative as required by the upstream license. The complete license text is in `LICENSE.txt`.

OpenConnect and all bundled third-party libraries retain their own copyright and license terms. This fork does not claim ownership of upstream code or third-party components. Original notices must remain intact. See `THIRD-PARTY-NOTICES.txt` and `THIRD-PARTY-LICENSES/` for the bundled runtime inventory and available license texts. The top-level GPLv2 text does not relicense the separate components.

AI development collaborator: ChatGPT (OpenAI) contributed as an AI-assisted development collaborator for implementation support, code review, debugging, build/release engineering, and documentation. ChatGPT is an AI tool, not a human author or rights holder. Project direction, final decisions, validation, ownership, and release responsibility remain with the human maintainer.

## Git history note

The public upstream GitHub mirror preserves upstream history through v1.5.3. The upstream project moved to GitLab; its Git transport returned HTTP 403 from this build environment. The official v1.6.2 source archive was therefore imported as the source baseline. This repository retains upstream commit history through v1.5.3, with the v1.6.2 source snapshot and OpenConnect+ modifications recorded in the initial fork import commit.
