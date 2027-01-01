<p align="center">
  <img src="https://raw.githubusercontent.com/ojooubeh/openconnect-plus/main/README-assets/openconnect-plus-icon.png" width="256" alt="آیکون اختصاصی برنامهٔ OpenConnect+">
</p>

<p align="center">
  <a href="README.md"><img src="https://img.shields.io/badge/English-English_Documentation-2f6f8f?style=for-the-badge" alt="English documentation"></a>
  <a href="https://github.com/ojooubeh/openconnect-plus/releases"><img src="https://img.shields.io/badge/version-1.0.0-536878?style=for-the-badge" alt="نسخه ۱٫۰٫۰"></a>
  <a href="https://github.com/ojooubeh/openconnect-plus/releases"><img src="https://img.shields.io/badge/platform-Windows%20x64-536878?style=for-the-badge" alt="ویندوز ۶۴ بیتی"></a>
</p>

# OpenConnect+ — راهنمای فارسی

**OpenConnect+** یک فورک جامعه‌محور و متمرکز بر ویندوز از پروژهٔ **[OpenConnect GUI](https://gitlab.com/openconnect/openconnect-gui)** است. مبنای کد رابط گرافیکی آن نسخهٔ **1.6.2** و موتور VPN آن **OpenConnect 9.21** است.

هدف پروژه حفظ کارکرد اصلی OpenConnect GUI ــ یعنی ارائهٔ یک رابط گرافیکی ساده برای اتصال به سرویس‌های VPN سازمانی مبتنی بر SSL ــ و در عین حال افزودن هویت مستقل محصول، تغییرات بسته‌بندی ویندوز، پشتیبان‌گیری و بازیابی پروفایل‌ها، تنظیمات ظاهری و درخواست فعال‌سازی Perfect Forward Secrecy (PFS) برای تمام نشست‌های VPN ایجادشده از طریق رابط گرافیکی است.

> **نکته دربارهٔ PFS:** برنامه برای هر نشست جدید، فعال‌بودن PFS را به موتور OpenConnect درخواست می‌کند. مجموعه رمزنگاری و ویژگی‌های امنیتی نهایی به پشتیبانی و تنظیمات سرور VPN وابسته است. این گزینه نمی‌تواند قابلیت پشتیبانی‌نشده‌ای را به سرور تحمیل کند و اعتبارسنجی گواهی سرور را نیز غیرفعال نمی‌کند.

## وضعیت پروژه

- نسخهٔ فورک: **1.0.0**
- نسخهٔ پایهٔ رابط گرافیکی: **OpenConnect GUI 1.6.2**
- موتور VPN: **OpenConnect 9.21**
- پلتفرم هدف: **Windows x64 با محیط ساخت MSYS2/UCRT64**
- فایل اجرایی: `openconnect-plus.exe`
- مسیر پیش‌فرض نصب: `C:\\Program Files\\OpenConnect-Plus`

سورس پروژه در محیط ساخت Windows/MSYS2 توسعه‌دهنده با موفقیت کامپایل شده است. اینستالر و بستهٔ ZIP نیز در تست جداگانهٔ نصب/استخراج و اجرای اولیه بررسی شده‌اند. با این حال، اتصال واقعی VPN و مذاکرهٔ PFS در سمت سرور هنوز با یک سرور آزمایشی مستقل تأیید نشده است. در حال حاضر تست خودکار CTest نیز برای پروژه تعریف نشده است.

انتشار فایل‌های اجرایی تا تکمیل بررسی سورس متناظر، شرایط بازتوزیع و امکان جایگزینی/پیوند مجدد کتابخانه‌ها متوقف می‌ماند. چک‌لیست این موارد در [RELEASE-LICENSE-CHECKLIST.md](RELEASE-LICENSE-CHECKLIST.md) قرار دارد. وجود فهرست مجوزها به‌تنهایی به معنی تأیید رعایت تمام تعهدات انتشار باینری نیست.

## امکانات

### قابلیت‌های افزوده‌شده به OpenConnect+

- **درخواست سراسری PFS از سمت کلاینت:** OpenConnect+ در موتور OpenConnect برای تمام نشست‌های VPN که از طریق رابط گرافیکی ایجاد می‌شوند، PFS را درخواست می‌کند. این رفتار سراسری است و گزینه‌ای جداگانه برای هر پروفایل نیست.
- **پشتیبان‌گیری و بازیابی رمزنگاری‌شدهٔ پروفایل‌ها:** خروجی‌گرفتن و بازیابی پروفایل‌های انتخاب‌شده با رمزنگاری احرازاصالت‌شدهٔ AES-256-GCM و PBKDF2-HMAC-SHA256 با ۶۰۰٬۰۰۰ دور. حداقل طول عبارت عبور ۸ نویسه است و هنگام بازیابی می‌توان پروفایل‌های تکراری را مدیریت کرد.
- **حالت‌های ظاهری:** انتخاب ظاهر System، Light یا Dark.

### قابلیت‌های اصلی حفظ‌شده از پروژهٔ پایه

OpenConnect+ یک فورک از رابط گرافیکی اصلی است، نه پیاده‌سازی مجدد پروتکل VPN. معماری و قابلیت‌های اصلی OpenConnect GUI از جمله مدیریت پروفایل‌های VPN، فرایندهای احراز هویت، گزارش اتصال و پشتیبانی پروتکل‌هایی که موتور OpenConnect ارائه می‌کند حفظ شده‌اند. سازگاری نهایی با هر سرویس VPN به نوع و تنظیمات سرور بستگی دارد.

## دریافت نسخه‌ها

<blockquote>
  <strong>OpenConnect+ 1.0.0 · Windows x64</strong><br>
  بستهٔ متناسب با شیوهٔ استفاده‌ات را انتخاب کن. لینک فایل‌های اجرایی پس از تکمیل بررسی مجوزها و انتشار نسخهٔ رسمی فعال می‌شوند.
</blockquote>

| بسته | توضیحات | دریافت |
|:--|:--|:--:|
| **نسخهٔ نصبی (Installer)** | نصب مرحله‌به‌مرحله و امکان حذف استاندارد از ویندوز. | [<img src="https://img.shields.io/badge/دریافت-Installer-2f6f8f?style=for-the-badge" alt="دریافت نسخه نصبی">](https://github.com/ojooubeh/openconnect-plus/releases/latest/download/OpenConnect-Plus-Setup.exe) |
| **نسخهٔ پرتابل (Portable ZIP)** | استخراج فایل فشرده و اجرای مستقیم `openconnect-plus.exe` بدون نصب. | [<img src="https://img.shields.io/badge/دریافت-Portable-2f6f8f?style=for-the-badge" alt="دریافت نسخه پرتابل">](https://github.com/ojooubeh/openconnect-plus/releases/latest/download/OpenConnect-Plus-Portable.zip) |
| **کد منبع (Source)** | دریافت آرشیو سورس نسخهٔ برچسب‌گذاری‌شدهٔ فعلی. | [<img src="https://img.shields.io/badge/دریافت-Source-536878?style=for-the-badge" alt="دریافت سورس">](https://github.com/ojooubeh/openconnect-plus/archive/refs/tags/v1.0.0.zip) |

**صحت‌سنجی فایل‌ها:** فایل هش SHA-512 هر بسته در کنار همان فایل در صفحهٔ انتشار قرار خواهد گرفت.

> **وضعیت انتشار:** مخزن سورس عمومی است، اما اینستالر و نسخهٔ پرتابل هنوز منتشر نشده‌اند. لینک‌های مستقیم بالا پس از بارگذاری فایل‌های تأییدشده در GitHub Release فعال خواهند شد. جزئیات موارد باقی‌مانده در [چک‌لیست بررسی مجوز انتشار](RELEASE-LICENSE-CHECKLIST.md) آمده است.

- [مشاهدهٔ تمام نسخه‌های انتشار](https://github.com/ojooubeh/openconnect-plus/releases)
- [مخزن کد منبع](https://github.com/ojooubeh/openconnect-plus)
- [گزارش ایراد و پیشنهاد](https://github.com/ojooubeh/openconnect-plus/issues)

## ساخت از سورس در ویندوز

مسیر ساخت پشتیبانی‌شده و آزمایش‌شده بر پایهٔ **MSYS2 UCRT64** است. دستورات زیر را در محیط MSYS معمولی یا MINGW64 اجرا نکنید.

۱. MSYS2 را نصب و پایگاه بسته‌های آن را به‌روزرسانی کنید.

۲. محیط **MSYS2 UCRT64** را باز کنید.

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

برای ساخت دستی با CMake به راهنمای [docs/build-openconnect-plus.md](docs/build-openconnect-plus.md) مراجعه کنید. نسخه‌ها و هش آرشیوهای وابستگی نیز در [BUILD-ENVIRONMENT-MANIFEST.md](BUILD-ENVIRONMENT-MANIFEST.md) ثبت شده‌اند.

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
- [راهنمای جایگزینی کتابخانه‌های Qt](docs/LGPL-RELINKING.md) — منشأ سورس Qt و روش جایگزینی DLLها.

برای هر انتشار باینری باید سورس و اسکریپت‌های ساخت دقیق تمام کتابخانه‌های LGPL همراه، و سازوکار لازم برای جایگزینی/پیوند مجدد کتابخانه‌های Qt بررسی و فراهم شود. همچنین فایل آمادهٔ Wintun مجوز باینری جداگانه و محدودکننده‌ای دارد و به معنای متن‌باز مورد تأیید OSI نیست؛ برای معرفی کل بسته به‌عنوان کاملاً متن‌باز باید راهکار دیگری برای Wintun انتخاب شود. انتشار عمومی مخزن سورس به‌تنهایی به معنی تأیید رعایت تمام تعهدات توزیع فایل‌های اجرایی نیست.

## مشارکت و گزارش ایراد

برای گزارش خطا و پیشنهاد قابلیت جدید از [بخش Issues در GitHub](https://github.com/ojooubeh/openconnect-plus/issues) استفاده کنید. در گزارش، نسخهٔ OpenConnect+، نسخهٔ ویندوز، نوع پروتکل/سرور VPN در صورت امکان و گزارش‌های پاک‌سازی‌شده را درج کنید. هرگز گذرواژه، کلید خصوصی، توکن احراز هویت یا تنظیمات حساس VPN را منتشر نکنید.

[executed on device: Evenfall (7c4b5a15-9b45-4f06-81c2-48ee3e2ee67d)]