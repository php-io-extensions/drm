# Log

## 2026-12-18

* **PHP 8.6**: the object offset is taken with C's `offsetof`. PHP 8.6 removed the `XtOffsetOf` macro, so `src/` did not compile there.
* **Floor**: libdrm 2.4.124, which Debian 13 ships; it was 2.4.125, which `configure` refused there. The nine `DRM_FORMAT_S*` constants, which 2.4.125 added, are registered where the headers have them (`#ifdef` in `stubs/constants.stub.php`); every other name the stubs bind is in 2.4.124's headers.
* **Version**: 0.12.0 in `composer.json` and `PHP_DRM_VERSION` (`php_drm.h`); `branch-alias` `dev-main` is `0.12.x-dev`. No API or behaviour change in this step.
* **Tests**: Pest v5, since Pest v4 does not install on PHP 8.6.
* **CI**: builds and tests PHP 8.6 beside 8.4 and 8.5; `.github/workflows/apt.yml` asks `php-io-extensions/apt` to build and publish a pushed `v*` tag. `composer.json` lists the packages a build needs, `libdrm-dev` and `pkgconf`, under `extra.venusian.system.apt.build`, where the apt build reads them.

## 2026-12-15

* Bundle created with ext-drm 0.11.0: 19 of 65 functions in `xf86drmMode.h`, 9 from `xf86drm.h`, 246 constants. [scanout](api/scanout.md), [build](runbooks/build.md).
* Built without a warning from `src/` on PHP 8.4: x86_64 Ubuntu 24.04 (libdrm 2.4.125), Pi 5 NTS and ZTS (2.4.134), Pi Zero 2 W (2.4.131).
* x86_64 probe build 11 passed, 1 skipped; Pi 5 NTS and ZTS 10 passed, 2 skipped; Pi Zero 2 W with `DRM_CONNECTOR=SPI-1` 11 passed, 1 skipped.
