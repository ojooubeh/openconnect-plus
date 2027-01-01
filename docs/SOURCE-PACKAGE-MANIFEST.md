# OpenConnect+ 1.0.0 — Corresponding Source Bundle

This document inventories the corresponding-source inputs prepared for OpenConnect+ 1.0.0. The archive is intended to accompany the Windows binary package; it does not change the separate license terms of third-party components.

## Included project sources

- `OpenConnect-Plus-Source-v1.0.0.zip` — OpenConnect+ GUI fork source, build scripts, notices and license texts.
- `OpenConnect-Plus-Qt-Corresponding-Source-v1.0.0.zip` — Qt Base 6.12.1-3 and Qt SCXML 6.12.1-1 source packages, exact MSYS2 PKGBUILD recipes and patches.

## MSYS2 corresponding source packages

Each `.src.tar.zst` contains its PKGBUILD, .SRCINFO, upstream source archive(s), and package patches. Package recipes are pinned to MSYS2/MINGW-packages commit `157876f0515dd5e3fb037e8e665b8cc2b770c138`, except `mingw-w64-crt` and `mingw-w64-winpthreads` which use recipe commit `7c985ce9bb1cfe1104d8d22294aa2b4ded02c19b` to match runtime version `14.0.0.r861.g1ab7bf398-1`, and `mingw-w64-libpng` which uses recipe commit `433ce7b2cb3ff79751e4a125974f7dfa25f60d57` to match `1.6.59-2`.

| Source package | Size (bytes) | SHA-256 |
|:--|--:|:--|
| `mingw-w64-brotli-1.2.1-2.src.tar.zst` | 650469 | `B73B8284F130FE3CEEA736EB168B2BC175884A20DF7658B50EE6B67890519370` |
| `mingw-w64-bzip2-1.0.8-4.src.tar.zst` | 823630 | `CE9283255F46B239D5B9D48DF8D7DF1769EC55BF3C339696B2C70F5A4B6A5631` |
| `mingw-w64-crt-14.0.0.r861.g1ab7bf398-1.src.tar.zst` | 65248231 | `B61BD403889E15881F8FF8D2D86EC603E32162F5020284607DD79A5701550488` |
| `mingw-w64-double-conversion-3.4.0-1.src.tar.zst` | 7042476 | `2D34E1D58FC8715D1E9A238CB555D91012131A5DA88652CFA7B27453E309D6A5` |
| `mingw-w64-expat-2.11.0-1.src.tar.zst` | 564524 | `968F49DF3A040735B771339B52320266C9B8E3001EB4443A25BBF993B91E28A3` |
| `mingw-w64-freetype-2.15.0-1.src.tar.zst` | 2723209 | `77292CBF981BFB819A36BC6E0A00B66A019D686437001819873377C8B76A74F3` |
| `mingw-w64-gcc-16.2.0-9.src.tar.zst` | 107251433 | `2C947BA510642A28445AA55EAFA14D84D543F68E4A2D08FED85363D6574EDBDA` |
| `mingw-w64-gettext-1.0-2.src.tar.zst` | 10272092 | `BF19ABAFBB00B5D6579A677EA6545019EE4EB4B6C9FDDB0507DD5833BFE1A95D` |
| `mingw-w64-glib2-2.90.3-2.src.tar.zst` | 5883054 | `76B07397D38EB5884728C300620F944E4F326E099E9C906EEDCA1FE6A419DA4A` |
| `mingw-w64-gmp-6.3.0-3.src.tar.zst` | 2097857 | `46063974A2C44472B23AB2E33921633C6CE423ACDEEF08D01A79AFB3A16A2DB2` |
| `mingw-w64-gnutls-3.8.14-5.src.tar.zst` | 7383362 | `BA4219378553C70C3D9DC9026AA181D69440C4C132595506759A36C196F689ED` |
| `mingw-w64-graphite2-1.3.15-1.src.tar.zst` | 13431138 | `7214CD7AC23403DCC483A0593B704EF62C9FE53F9E45810DB5900FF8A6B22351` |
| `mingw-w64-harfbuzz-15.2.0-4.src.tar.zst` | 20769333 | `2FE1F7588777789758392EDC6777784F078AAEC9B7C8647D283BA5F172F81138` |
| `mingw-w64-icu-79.1-1.src.tar.zst` | 26691229 | `685A2EC22ACB182F6E783F22C515E5FE7C1DD29BE90ABB3A5E97E42045F3E135` |
| `mingw-w64-leancrypto-1.9.1-1.src.tar.zst` | 52501039 | `2AB211E709E7A78B35B7B06A02D2D4E6615B373701C2C85A0AEC03BD85DCCEAD` |
| `mingw-w64-libb2-0.98.1-3.src.tar.zst` | 538759 | `4102818D39395A4D05C7D52E9E83502E9E142D3D08FA358F82D5666552E7B5E9` |
| `mingw-w64-libffi-3.8.3-1.src.tar.zst` | 1776972 | `0E7A935F1E321828B0D3F9F1D0028BB7A24AE63F518B9C47712F6DC4D7FE1E27` |
| `mingw-w64-libiconv-1.19.1-1.src.tar.zst` | 5340085 | `B3FDC8110B16386C74C4CB1BBA9F6CD87D0DF0C9AE52D48F5B4C6B9C08D8F317` |
| `mingw-w64-libidn2-2.3.8-5.src.tar.zst` | 2169431 | `2A0909FD06347F4556481FF11699D1B185C1AA1C7D2C163B673D8DD409B161E8` |
| `mingw-w64-libpng-1.6.59-2.src.tar.zst` | 1616669 | `15C89CF02ABBF92C8761A2C6D4BB992A2E9E7DAFD22B1F3308B020E8A868235E` |
| `mingw-w64-libtasn1-4.21.0-3.src.tar.zst` | 1754611 | `1AEA3A66DB0DE509BF01F5F7C44C32C18D13DFDF3A2DA90C46A253D9F7F131F9` |
| `mingw-w64-libunistring-1.5-1.src.tar.zst` | 4982293 | `698B79977F979B41FD84F332D186EC0C78AF06B7E0EF048AA50596B1B073C1F0` |
| `mingw-w64-libxml2-2.15.4-3.src.tar.zst` | 3819261 | `F93E8E131A076A220EEC4A0BBEBE03C631B1992FDC4B6D9615D5636C4C7DDB94` |
| `mingw-w64-lz4-1.12.0-1.src.tar.zst` | 624382 | `5F427963B1B553D6DE2901EECC4831720C75910F8600A320AC0DD5E70D7A8470` |
| `mingw-w64-md4c-0.6.0-1.src.tar.zst` | 272469 | `BB47C934222B84F2590790EAEE72DAC86F8D7B0EDD50B4128D1949BBB5766A50` |
| `mingw-w64-nettle-4.0-1.src.tar.zst` | 2635065 | `DDA9AD1F45F1CBD0EBEE8B0D88893C331D55FFAEFA5FEA59F9D5355E8B5D238D` |
| `mingw-w64-openssl-4.1.1-3.src.tar.zst` | 55874853 | `3C80D8B3885071900FF9AF5722D05059F5CBECFD819F79564DEFFA55FBF41769` |
| `mingw-w64-p11-kit-0.26.6-2.src.tar.zst` | 1164688 | `E76E1DC1C870724553B02F53ECE2DB101121639289298E2635C30B32DDC5D871` |
| `mingw-w64-pcre2-10.50-2.src.tar.zst` | 2580244 | `D685240F60A8B7E9045B5261A9CA0B680592379330A1E43406A14F658FF9BC06` |
| `mingw-w64-spdlog-1.17.0-3.src.tar.zst` | 284133 | `1D8CD1CF8F1C36ECBD1486F76FC3168432402384D8055D15D8A596B343F3F1DF` |
| `mingw-w64-winpthreads-14.0.0.r861.g1ab7bf398-1.src.tar.zst` | 64725900 | `2F6C14AE8010E57CD120F259500537247093850A82F6D2DACF4AC4E0C8360267` |
| `mingw-w64-zlib-1.4-4.src.tar.zst` | 1326175 | `E9DC2273BF728867699B20558E538833DE0CB529DFEE5F575620468CA7C94682` |
| `mingw-w64-zstd-1.6.0-1.src.tar.zst` | 2534449 | `3B5A368D2A708896AC5E8C45AC896FBD3C8AF251FA69173865AD7EEA96F34E27` |

## Upstream source archives and build inputs

| File | Size (bytes) | SHA-256 |
|:--|--:|:--|
| `build_deps_mingw@msys2-v921.sh` | 9905 | `FFF2660D11B4129186080FB87EA830B19F6734A38DD037DB08DD642EA7AEED7A` |
| `build_mingw@msys2.sh` | 3266 | `3A0A49B811D3F34C01BDF6CEC4EB588706494DC78CD6973F02EF0C140663E874` |
| `openconnect-9.21-mingw-secure-api.patch` | 900 | `D83BDC2E433E4AFA055D0FC99993C457DD539076D3E1C8BF58D0CC6224E33B05` |
| `openconnect-v9.21.tar.gz` | 4856819 | `EF0C875F3F8D8CC00E9647F36F87F2DD7D4CCAD02C47C82F2DC5BA6B37EDAB06` |
| `qt-solutions-777e95ba69952f11eaec0adfb0cb987fabcdecb3.tar.gz` | 1371791 | `4AE03C300A5E45EA9FF534414D1C5F9405DF4DA04D5DF9E9B8A1CD5B83331F62` |
| `spdlog-7c02e204c92545f869e2f04edaab1f19fe8b19fd.tar.gz` | 264002 | `7C9D05B5127E78CBAB6521A39C48E7B6452CF78AFAF7E584138F2E3BFCCF967D` |
| `vpnc-scripts-4ed41c21e3857f96ab935b45092bbb07c3ccd5be.tar.gz` | 45093 | `6ECE0EDBF3D47384A6A6D80996B1FE92209F731BF8E26BBEF9F61B848D9E577E` |
| `wintun/LICENSE.txt` | 5431 | `183ADAC21E7D96C508C8FD34D394B7B6708BC81564AD1BAD61AB66143A008CD2` |
| `wintun/README.md` | 13916 | `558D828FE4B2D64CC33AB79DEAEEA883516852AF85FACBB4E5AF5F7672504163` |
| `wintun-0.14.1-source.tar.gz` | 69229 | `0C47EDEFD6F8BB622FCB9D628863280CEA39635B46611B09182824017E692D9D` |

## Build and verification notes

- OpenConnect engine source is the upstream `v9.21` tag (commit `8b702bf2dbaf11302ed98629214b1df5d50a12aa`) plus `openconnect-9.21-mingw-secure-api.patch`.
- The exact `vpnc-scripts` source commit is `4ed41c21e3857f96ab935b45092bbb07c3ccd5be`.
- Qt Solutions source is commit `777e95ba69952f11eaec0adfb0cb987fabcdecb3`.
- spdlog source is commit `7c02e204c92545f869e2f04edaab1f19fe8b19fd` (v1.13.0).
- Wintun 0.14.1 source is included separately from the official prebuilt DLL license. The prebuilt DLL is independently licensed; do not infer its license from the GPLv2 source tree.
- Source package archives were generated with `makepkg-mingw --allsource`; PKGBUILD SHA-256 source checks passed. PGP signature verification was skipped where signing keys were unavailable; the signature files are retained in the corresponding source packages for independent verification.
- Build commands and UCRT64 toolchain details are documented in the included project source and `BUILD-ENVIRONMENT-MANIFEST.md`.

## Rebuilding

1. Extract the project source archive.
2. Extract the Qt corresponding-source archive and the MSYS2 `.src.tar.zst` packages.
3. Use MSYS2 UCRT64 and the exact package recipes/build configuration included with the source packages.
4. Run `bash contrib/build_deps_mingw@msys2-v921.sh`.
5. Run `BUILD_TYPE=Release bash contrib/build_mingw@msys2.sh`.
6. Follow `docs/LGPL-RELINKING.md` for Qt replacement/relinking information.

This bundle is a source and build-input collection, not a legal opinion or a certification that every binary redistribution condition has been met.

[executed on device: Evenfall (7c4b5a15-9b45-4f06-81c2-48ee3e2ee67d)]