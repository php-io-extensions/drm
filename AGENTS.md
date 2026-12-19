# Agent guidance — php-io-extensions/drm

1. **Read [`.okf/index.md`](.okf/index.md) first** before changing the API, the C, or packaging.
2. **libdrm, 1:1.** One PHP function is one libdrm function, under its C name, every C parameter its own PHP parameter in C order. Constants are the C constants, registered with `@cvalue`. No defaults, no composites, no conveniences.
3. **Floor 2.4.124**, Debian 13's. Every name a stub binds is in that version's headers, or sits inside `#ifdef`: the nine `DRM_FORMAT_S*` formats, which 2.4.125 added. The library is the distribution's and is not vendored.
4. **Failure is libdrm's own**: a negative int or null, with errno kept for `drm_errno()`. That function is glue.
5. **Handles** (`drmModeRes`, `drmModeConnector`, `drmModeEncoder`, `drmModeCrtc`) carry readonly copies of the struct's fields, made once: libdrm never changes the struct afterwards. `drmModeModeInfo` and `drmModeClip` are value structs, copied both ways.
6. **Refusals** are only for a call that would end the process. There is one site, `drm-null-handle`, with a probe in `tests/Probes`. Everything else passes through to libdrm.
7. **`bindings.json`**: `glue`, `helpers`, `sites` and `typemap` are Angel's to edit.
8. **The stub is the declaration.** Edit `stubs/*.stub.php`, regenerate with `gen_stub.php stubs`, commit both. Never hand-edit `*_arginfo.h`.
9. **Build** on Linux: `bash install-debian-trixie.sh`. A Mac cannot compile this extension. No warnings from `src/`, on NTS and ZTS.
10. **Tests are Pest v5.** `DRM_CONNECTOR` names a connector `ScanoutTest` may draw on. Never name one whose screen is in use.
11. **Durable facts go in `.okf`.** Update the concept, bump its `generated.at`, append `.okf/log.md`.
12. **Version** is `PHP_DRM_VERSION` in `php_drm.h`: 0.12.0. It moves with `composer.json`, and only past a published tag.
