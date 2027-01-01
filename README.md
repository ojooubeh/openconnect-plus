[Reading 221 lines from start (total: 221 lines, 0 remaining)]

# OpenConnect+

**OpenConnect+** is a Windows-focused, community-maintained fork of **[OpenConnect GUI](https://gitlab.com/openconnect/openconnect-gui)**. It uses the upstream GUI **1.6.2** source baseline and the **OpenConnect 9.21** VPN engine.

OpenConnect+ keeps the upstream project's purpose—a straightforward graphical client for enterprise SSL VPNs—while adding a distinct product identity, Windows packaging changes, profile backup/restore, appearance options, and a client-side request to enable Perfect Forward Secrecy (PFS) for every GUI-created VPN session.

> **PFS note:** OpenConnect+ explicitly requests PFS from the OpenConnect engine for each new session. The final negotiated cipher suite and security properties remain dependent on the VPN server and its configuration. This setting cannot force a server to support PFS, and it does not bypass certificate validation.

## Project status

- Fork version: **1.0.0**
- Upstream GUI baseline: **OpenConnect GUI 1.6.2**
- VPN engine: **OpenConnect 9.21**
- Target platform: **Windows x64 (MSYS2/MinGW-w64 build)**
- Application executable: `openconnect-plus.exe`
- Default installation directory: `C:\\Program Files\\OpenConnect-Plus`

The source tree builds successfully in the maintainer's Windows/MSYS2 environment. The installer and ZIP package have passed isolated installation/extraction and launch smoke tests. A live VPN connection and server-side PFS negotiation have **not** been independently verified against a test server. Automated CTest tests are not currently defined.

Prebuilt binary publication is intentionally gated on completing the corresponding-source and redistribution/relinking checks listed in [RELEASE-LICENSE-CHECKLIST.md](RELEASE-LICENSE-CHECKLIST.md). Do not treat the presence of a license inventory as proof that every binary redistribution obligation is already satisfied.

## Features

### Fork-specific features and changes

- **Forced client-side PFS request:** the application enables PFS in the OpenConnect engine for each GUI-created VPN session; it is not a per-profile toggle.
- **Profile backup and restore:** export and restore selected VPN profiles using AES-256-GCM authenticated encryption and PBKDF2-HMAC-SHA256 (600,000 iterations). A passphrase of at least 8 characters is required. Restore supports duplicate-profile handling.
- **Independent product identity:** OpenConnect+ application name, executable, icon, About attribution, release endpoints, and Windows installation namespace.
- **Updated application icon:** a redesigned lock-based application icon with a contrasting outline for improved visibility on light and dark backgrounds. Existing connection-state icons are retained.
- **Appearance modes:** System, Light, and Dark.
- **Authentication dialog improvements:** customized authentication prompts and a Remember Password option.
- **Profile data preservation:** profile group names are stored and restored independently of batch/password-storage settings.
- **Safer dialog handling:** confirmation dialogs only accept an explicit affirmative action; closing or pressing Escape is not treated as acceptance.
- **Temporary-file error handling:** certificate/key operations now report temporary-file creation/open failures instead of continuing with an invalid file.
- **Update and release integration:** update checks and support links point to the OpenConnect+ GitHub repository.
- **Windows packaging adjustments:** independent install paths and product naming, NSIS installer, and an extractable ZIP package.

### Upstream functionality retained

OpenConnect+ is a fork, not a replacement VPN protocol implementation. It retains the upstream OpenConnect GUI architecture and supported functionality, including VPN profile management, authentication workflows, connection logs, and the protocol support provided by the bundled OpenConnect engine. Actual VPN compatibility depends on the server and its configuration.

## Downloads

When binary redistribution checks are complete, the GitHub Releases page will provide two Windows x64 packages:

1. **Installer** — guided Windows installation and uninstallation.
2. **Portable ZIP** — extract the archive to a folder and run `openconnect-plus.exe`; no installation step is intended.

Each published binary will include a SHA-512 checksum. Until the release checklist is closed for the exact artifacts, use the source and build instructions below rather than redistributing the locally generated binaries.

- Source repository: https://github.com/ojooubeh/openconnect-plus
- Releases: https://github.com/ojooubeh/openconnect-plus/releases
- Issue tracker: https://github.com/ojooubeh/openconnect-plus/issues

## Build from source (Windows)

The supported build path uses **MSYS2 MINGW64**. Do not run the following commands in the plain MSYS shell.

1. Install MSYS2 and update its package database.
2. Open the **MSYS2 MinGW x64** shell.
3. Clone this repository and enter its root directory.
4. Build the OpenConnect 9.21 runtime and development archives:

   ```bash
   bash contrib/build_deps_mingw@msys2-v921.sh
   ```

5. Build and package OpenConnect+:

   ```bash
   bash contrib/build_mingw@msys2.sh
   ```

The dependency script creates local archives under `external/`; these generated files are intentionally not committed. It also downloads the pinned Wintun 0.14.1 archive and verifies its SHA-256 checksum before use.

For a manual CMake build, see [docs/build-openconnect-plus.md](docs/build-openconnect-plus.md).

## Base projects, acknowledgements, and credits

OpenConnect+ would not exist without the work of the upstream projects and their contributors. This fork does not claim authorship of their original code and is not an official release or endorsement by those projects.

- **OpenConnect GUI** — the graphical application this fork is derived from; upstream source and development: [GitLab: openconnect/openconnect-gui](https://gitlab.com/openconnect/openconnect-gui). The 1.6.2 source baseline is credited to the upstream project. Special thanks to **Nikos Mavrogiannopoulos** (author), **Ľubomír Carik** (maintainer, active 2016–2021), and all GUI contributors.
- **OpenConnect** — the VPN engine used by this application; project documentation and source: [OpenConnect](https://www.infradead.org/openconnect/). Thanks to **David Woodhouse** and all OpenConnect contributors and maintainers.
- **Qt** — the cross-platform application framework used by the GUI: [Qt Project](https://www.qt.io/) and [Qt source repositories](https://code.qt.io/). Thanks to the Qt developers and community.
- **Wintun** — the Windows tunnel component: [Wintun](https://www.wintun.net/). Thanks to **Jason A. Donenfeld** and the Wintun/WireGuard contributors. Important: the prebuilt `wintun.dll` from wintun.net is governed by a separate binary license, not the GPLv2 source license; it restricts modification and limits redistribution to stated conditions. It is therefore not an OSI-approved open-source binary. The current application source is public, but the current bundled binary set must not be described as wholly open source.
- **MSYS2 / MinGW-w64** — Windows build toolchain and package environment: [MSYS2](https://www.msys2.org/) and [MinGW-w64](https://www.mingw-w64.org/).
- **vpnc-scripts** — routing and DNS helper scripts used by OpenConnect: [vpnc-scripts](https://gitlab.com/openconnect/vpnc-scripts).

We also thank every upstream contributor whose work is preserved in this fork, including contributors not individually named here.

## Licensing and third-party components

The OpenConnect GUI-derived application code is licensed under **GNU GPL version 2 or (at your option) any later version**, as stated in the upstream source. The OpenConnect engine and bundled runtime components retain their own separate licenses; the top-level GUI license does not relicense those components.

Read these files before modifying or redistributing the project:

- [LICENSE.txt](LICENSE.txt) — GUI license text.
- [FORK-NOTICE.md](FORK-NOTICE.md) — fork provenance and changes.
- [THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt) — bundled component inventory and upstream pointers.
- [THIRD-PARTY-LICENSES/](THIRD-PARTY-LICENSES/) — third-party license texts available in this source tree.
- [RELEASE-LICENSE-CHECKLIST.md](RELEASE-LICENSE-CHECKLIST.md) — outstanding source, relinking, and binary redistribution checks.

The exact corresponding source/build materials for all bundled LGPL-covered runtime components and the Qt replacement/relinking mechanism must be verified for each binary release. The official prebuilt Wintun DLL also has a separate restrictive binary license and is not an OSI-approved open-source binary; a distribution advertised as wholly open source needs a different Wintun strategy. A source-only repository publication does not by itself certify a binary package as compliant.

## Contributing and reporting issues

Please use the [GitHub issue tracker](https://github.com/ojooubeh/openconnect-plus/issues) for reproducible bug reports and feature requests. Include the OpenConnect+ version, Windows version, VPN protocol/server type where safe to disclose, and relevant sanitized logs. Never post passwords, private keys, authentication tokens, or sensitive VPN configuration.

---

# فارسی

**OpenConnect+** یک فورک جامعه‌محور و متمرکز بر ویندوز از پروژهٔ **[OpenConnect GUI](https://gitlab.com/openconnect/openconnect-gui)** است. مبنای کد رابط گرافیکی آن نسخهٔ **1.6.2** و موتور VPN آن **OpenConnect 9.21** است.

هدف پروژه حفظ کارکرد اصلی OpenConnect GUI ــ یعنی ارائهٔ یک رابط گرافیکی ساده برای اتصال به سرویس‌های VPN سازمانی مبتنی بر SSL ــ و در عین حال افزودن هویت مستقل محصول، تغییرات بسته‌بندی ویندوز، پشتیبان‌گیری و بازیابی پروفایل‌ها، تنظیمات ظاهری و درخواست فعال‌سازی Perfect Forward Secrecy (PFS) برای تمام نشست‌های VPN ایجادشده از طریق رابط گرافیکی است.

> **نکته دربارهٔ PFS:** برنامه برای هر نشست جدید، فعال‌بودن PFS را به موتور OpenConnect درخواست می‌کند. مجموعه رمزنگاری و ویژگی‌های امنیتی نهایی به پشتیبانی و تنظیمات سرور VPN وابسته است. این گزینه نمی‌تواند قابلیت پشتیبانی‌نشده‌ای را به سرور تحمیل کند و اعتبارسنجی گواهی سرور را نیز غیرفعال نمی‌کند.

## وضعیت پروژه

- نسخهٔ فورک: **1.0.0**
- نسخهٔ پایهٔ رابط گرافیکی: **OpenConnect GUI 1.6.2**
- موتور VPN: **OpenConnect 9.21**
- پلتفرم هدف: **Windows x64 با ابزار ساخت MSYS2/MinGW-w64**
- فایل اجرایی: `openconnect-plus.exe`
- مسیر پیش‌فرض نصب: `C:\\Program Files\\OpenConnect-Plus`

سورس پروژه در محیط ساخت Windows/MSYS2 توسعه‌دهنده با موفقیت کامپایل شده است. اینستالر و بستهٔ ZIP نیز در تست جداگانهٔ نصب/استخراج و اجرای اولیه بررسی شده‌اند. با این حال، اتصال واقعی VPN و مذاکرهٔ PFS در سمت سرور هنوز با یک سرور آزمایشی مستقل تأیید نشده است. در حال حاضر تست خودکار CTest نیز برای پروژه تعریف نشده است.

انتشار فایل‌های اجرایی تا تکمیل بررسی سورس متناظر، شرایط بازتوزیع و امکان جایگزینی/پیوند مجدد کتابخانه‌ها متوقف می‌ماند. چک‌لیست این موارد در [RELEASE-LICENSE-CHECKLIST.md](RELEASE-LICENSE-CHECKLIST.md) قرار دارد. وجود فهرست مجوزها به‌تنهایی به معنی تأیید رعایت تمام تعهدات انتشار باینری نیست.

## امکانات

### امکانات اختصاصی و تغییرات OpenConnect+

- **درخواست اجباری PFS از سمت کلاینت:** برنامه در زمان ایجاد هر نشست VPN از طریق رابط گرافیکی، PFS را در موتور OpenConnect فعال می‌کند؛ این قابلیت به‌صورت سراسری اعمال می‌شود و تنظیم جداگانه‌ای برای هر پروفایل نیست.
- **پشتیبان‌گیری و بازیابی پروفایل‌ها:** امکان خروجی‌گرفتن و بازیابی پروفایل‌های انتخاب‌شده با رمزنگاری احرازاصالت‌شدهٔ AES-256-GCM و مشتق‌سازی کلید PBKDF2-HMAC-SHA256 با ۶۰۰٬۰۰۰ دور. حداقل طول عبارت عبور ۸ نویسه است. هنگام بازیابی، امکان مدیریت پروفایل‌های تکراری وجود دارد.
- **هویت مستقل محصول:** نام OpenConnect+، فایل اجرایی، آیکون، متن بخش About، نشانی‌های انتشار و به‌روزرسانی و مسیر نصب مستقل در ویندوز.
- **آیکون اختصاصی برنامه:** طراحی دوبارهٔ آیکون مبتنی بر قفل با حاشیهٔ متضاد برای دیده‌شدن بهتر روی پس‌زمینه‌های روشن و تاریک. آیکون‌های وضعیت اتصال اصلی دست‌نخورده باقی مانده‌اند.
- **حالت‌های ظاهری:** System، Light و Dark.
- **بهبود پنجره‌های احراز هویت:** پنجره‌ها و پیام‌های سفارشی برای دریافت اطلاعات احراز هویت به‌همراه گزینهٔ Remember Password.
- **حفظ اطلاعات گروه پروفایل:** نام گروه پروفایل مستقل از تنظیمات حالت دسته‌ای و ذخیرهٔ رمز عبور ذخیره و بازیابی می‌شود.
- **مدیریت امن‌تر پنجره‌های تأیید:** فقط انتخاب صریح گزینهٔ تأیید پذیرفته می‌شود؛ بستن پنجره یا فشردن Escape به‌اشتباه به‌عنوان تأیید در نظر گرفته نمی‌شود.
- **مدیریت خطای فایل موقت:** در عملیات مرتبط با گواهی و کلید، خطای ایجاد یا بازکردن فایل موقت گزارش می‌شود و برنامه با فایل نامعتبر ادامه نمی‌دهد.
- **یکپارچه‌سازی انتشار و به‌روزرسانی:** نشانی بررسی نسخه‌های جدید و پشتیبانی به مخزن GitHub پروژهٔ OpenConnect+ منتقل شده است.
- **تغییرات بسته‌بندی ویندوز:** نام‌گذاری و مسیر نصب مستقل، اینستالر NSIS و بستهٔ ZIP قابل استخراج.

### قابلیت‌های اصلی حفظ‌شده از پروژهٔ پایه

OpenConnect+ یک فورک از رابط گرافیکی اصلی است، نه پیاده‌سازی مجدد پروتکل VPN. معماری و قابلیت‌های اصلی OpenConnect GUI از جمله مدیریت پروفایل‌های VPN، فرایندهای احراز هویت، گزارش اتصال و پشتیبانی پروتکل‌هایی که موتور OpenConnect ارائه می‌کند حفظ شده‌اند. سازگاری نهایی با هر سرویس VPN به نوع و تنظیمات سرور بستگی دارد.

## دریافت نسخه‌ها

پس از تکمیل بررسی‌های مربوط به بازتوزیع باینری، صفحهٔ Releases دو بستهٔ Windows x64 ارائه خواهد کرد:

۱. **نسخهٔ نصبی (Installer):** نصب و حذف برنامه از طریق راهنمای نصب ویندوز.

۲. **نسخهٔ پرتابل (Portable ZIP):** استخراج فایل فشرده در یک پوشه و اجرای مستقیم `openconnect-plus.exe`؛ این نسخه برای استفاده بدون نصب طراحی شده است.

برای هر فایل اجرایی، هش SHA-512 نیز منتشر خواهد شد. تا زمانی که چک‌لیست مجوزها برای فایل‌های دقیق همان انتشار تکمیل نشده باشد، فایل‌های اجرایی محلی را به‌عنوان نسخهٔ عمومی و آمادهٔ توزیع منتشر یا بازتوزیع نکنید.

- مخزن سورس: https://github.com/ojooubeh/openconnect-plus
- نسخه‌های انتشار: https://github.com/ojooubeh/openconnect-plus/releases
- گزارش ایراد و پیشنهادها: https://github.com/ojooubeh/openconnect-plus/issues

## ساخت از سورس در ویندوز

مسیر ساخت پشتیبانی‌شده بر پایهٔ **MSYS2 MINGW64** است. دستورات زیر را در محیط MSYS معمولی اجرا نکنید.

۱. MSYS2 را نصب و پایگاه بسته‌های آن را به‌روزرسانی کنید.

۲. محیط **MSYS2 MinGW x64** را باز کنید.

۳. مخزن را Clone کنید و وارد پوشهٔ اصلی پروژه شوید.

۴. آرشیوهای توسعه و زمان اجرای OpenConnect 9.21 را بسازید:

   ```bash
   bash contrib/build_deps_mingw@msys2-v921.sh
   ```

۵. رابط گرافیکی OpenConnect+ را بسازید و بسته‌بندی کنید:

   ```bash
   bash contrib/build_mingw@msys2.sh
   ```

اسکریپت وابستگی‌ها آرشیوهای محلی را در پوشهٔ `external/` تولید می‌کند؛ این فایل‌های تولیدشده عمداً در Git قرار نمی‌گیرند. همچنین نسخهٔ ثابت Wintun 0.14.1 را دریافت و پیش از استفاده، هش SHA-256 آن را بررسی می‌کند.

برای ساخت دستی با CMake به راهنمای [docs/build-openconnect-plus.md](docs/build-openconnect-plus.md) مراجعه کنید.

## پروژه‌های پایه، قدردانی و اعتبار توسعه‌دهندگان

OpenConnect+ بدون تلاش پروژه‌های پایه و مشارکت‌کنندگان آن‌ها ممکن نبود. این فورک ادعای مالکیت یا نویسندگی کدهای اصلی آن پروژه‌ها را ندارد و انتشار رسمی یا مورد تأیید آن‌ها محسوب نمی‌شود.

- **OpenConnect GUI** — پروژهٔ رابط گرافیکی که OpenConnect+ از آن منشعب شده است: [مخزن رسمی در GitLab](https://gitlab.com/openconnect/openconnect-gui). نسخهٔ 1.6.2 مبنای کد رابط گرافیکی این فورک است. سپاس ویژه از **Nikos Mavrogiannopoulos** (نویسنده)، **Ľubomír Carik** (نگه‌دارندهٔ پروژه و فعال در سال‌های ۲۰۱۶ تا ۲۰۲۱) و تمام مشارکت‌کنندگان OpenConnect GUI.
- **OpenConnect** — موتور VPN مورد استفادهٔ این برنامه: [وب‌سایت و مستندات OpenConnect](https://www.infradead.org/openconnect/). از **David Woodhouse** و تمام توسعه‌دهندگان و نگه‌دارندگان OpenConnect بابت توسعه و نگه‌داری این موتور سپاسگزاریم.
- **Qt** — چارچوب نرم‌افزاری مورد استفاده برای رابط گرافیکی: [پروژهٔ Qt](https://www.qt.io/) و [مخازن سورس Qt](https://code.qt.io/). از توسعه‌دهندگان و جامعهٔ Qt تشکر می‌کنیم.
- **Wintun** — جزء تونل شبکهٔ ویندوز: [Wintun](https://www.wintun.net/). از **Jason A. Donenfeld** و مشارکت‌کنندگان Wintun و WireGuard سپاسگزاریم. نکتهٔ مهم: فایل باینری آمادهٔ `wintun.dll` که از وب‌سایت Wintun دریافت می‌شود، مجوزی مستقل از مجوز GPLv2 سورس دارد؛ این مجوز تغییر باینری را محدود می‌کند و بازتوزیع آن نیز تابع شروط مشخصی است. بنابراین این باینری، متن‌باز به معنای تأییدشده توسط OSI نیست. سورس OpenConnect+ عمومی است، اما مجموعهٔ باینری فعلی را نباید کاملاً متن‌باز معرفی کرد.
- **MSYS2 / MinGW-w64** — ابزارها و محیط بسته‌بندی مورد استفاده برای ساخت نسخهٔ ویندوز: [MSYS2](https://www.msys2.org/) و [MinGW-w64](https://www.mingw-w64.org/).
- **vpnc-scripts** — اسکریپت‌های کمکی مسیریابی و DNS مورد استفادهٔ OpenConnect: [پروژهٔ vpnc-scripts](https://gitlab.com/openconnect/vpnc-scripts).

همچنین از تمام مشارکت‌کنندگان پروژه‌های بالادستی که کد و تلاش آن‌ها در این فورک حفظ شده است، از جمله افرادی که نامشان جداگانه ذکر نشده، قدردانی می‌کنیم.

## مجوز و اجزای شخص ثالث

کد رابط گرافیکی مشتق‌شده از OpenConnect GUI تحت **GNU GPL نسخهٔ ۲ یا (به انتخاب شما) هر نسخهٔ بعدی** منتشر می‌شود؛ مطابق مجوز اعلام‌شده در سورس بالادستی. موتور OpenConnect و کتابخانه‌های همراه، مجوزهای مستقل خود را حفظ می‌کنند. مجوز اصلی رابط گرافیکی، مجوز اجزای مستقل دیگر را تغییر نمی‌دهد.

پیش از تغییر یا بازتوزیع پروژه، فایل‌های زیر را مطالعه کنید:

- [LICENSE.txt](LICENSE.txt) — متن مجوز رابط گرافیکی.
- [FORK-NOTICE.md](FORK-NOTICE.md) — منشأ فورک و تغییرات آن.
- [THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt) — فهرست اجزای همراه و نشانی منابع اصلی.
- [THIRD-PARTY-LICENSES/](THIRD-PARTY-LICENSES/) — متن مجوزهای شخص ثالث موجود در سورس.
- [RELEASE-LICENSE-CHECKLIST.md](RELEASE-LICENSE-CHECKLIST.md) — بررسی‌های باقی‌مانده دربارهٔ سورس متناظر، امکان جایگزینی/پیوند مجدد و توزیع فایل‌های اجرایی.

برای هر انتشار باینری باید سورس و اسکریپت‌های ساخت دقیق تمام کتابخانه‌های LGPL همراه، و سازوکار لازم برای جایگزینی/پیوند مجدد کتابخانه‌های Qt بررسی و فراهم شود. همچنین فایل آمادهٔ Wintun مجوز باینری جداگانه و محدودکننده‌ای دارد و به معنای متن‌باز مورد تأیید OSI نیست؛ برای معرفی کل بسته به‌عنوان کاملاً متن‌باز باید راهکار دیگری برای Wintun انتخاب شود. انتشار عمومی مخزن سورس به‌تنهایی به معنی تأیید رعایت تمام تعهدات توزیع فایل‌های اجرایی نیست.

## مشارکت و گزارش ایراد

برای گزارش خطا و پیشنهاد قابلیت جدید از [بخش Issues در GitHub](https://github.com/ojooubeh/openconnect-plus/issues) استفاده کنید. در گزارش، نسخهٔ OpenConnect+، نسخهٔ ویندوز، نوع پروتکل/سرور VPN در صورت امکان و گزارش‌های پاک‌سازی‌شده را درج کنید. هرگز گذرواژه، کلید خصوصی، توکن احراز هویت یا تنظیمات حساس VPN را منتشر نکنید.

[executed on device: Evenfall (7c4b5a15-9b45-4f06-81c2-48ee3e2ee67d)]