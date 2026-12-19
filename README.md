<div align="center" id="header">

<h1>ext-drm</h1>

<h3>Put pixels on a Linux screen with no desktop, in PHP 8.4+</h3>

[![CI](https://img.shields.io/github/actions/workflow/status/php-io-extensions/drm/ci.yml?style=flat-square&label=CI)](https://github.com/php-io-extensions/drm/actions/workflows/ci.yml)
[![Mode setting](https://img.shields.io/badge/mode_setting-29.2%25_%2819%2F65%29-blue?style=flat-square)](SUPPORT.md)
[![Packagist](https://img.shields.io/packagist/v/php-io-extensions/drm?style=flat-square)](https://packagist.org/packages/php-io-extensions/drm)
[![License](https://img.shields.io/github/license/php-io-extensions/drm?style=flat-square)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-linux-blue?style=flat-square&logo=linux&logoColor=white)](#requirements)

</div>

Linux drives every screen through DRM: HDMI, a Pi's DSI panel, even a small SPI panel with a kernel driver. libdrm is the C library for it. This extension binds the part of libdrm that finds a screen, sets its mode and shows your memory on it, one to one, under the C names.

<b>The only problem?</b> One program at a time may set modes, and a desktop session is that program. Run this from a console boot.

## Basic usage

List the screens:

```php
$fd = posix_open('/dev/dri/card0', O_RDWR | O_CLOEXEC);
$resources = drmModeGetResources($fd);

foreach ($resources->connectors as $id) {
    $connector = drmModeGetConnector($fd, $id);
    echo drmModeGetConnectorTypeName($connector->connector_type), '-', $connector->connector_type_id;
    echo $connector->connection === DRM_MODE_CONNECTED ? " {$connector->modes[0]->name}\n" : " nothing attached\n";
}
```

Show a buffer on one:

```php
$mode = $connector->modes[0];
drmModeCreateDumbBuffer($fd, $mode->hdisplay, $mode->vdisplay, 32, 0, $handle, $pitch, $size);
drmModeAddFB2($fd, $mode->hdisplay, $mode->vdisplay, DRM_FORMAT_XRGB8888, [$handle, 0, 0, 0], [$pitch, 0, 0, 0], [0, 0, 0, 0], $fb, 0);

drmModeMapDumbBuffer($fd, $handle, $offset);
$address = mmap(0, $size, PROT_READ | PROT_WRITE, MAP_SHARED, $fd, $offset);

drmModeSetCrtc($fd, $resources->crtcs[0], $fb, 0, 0, [$connector->connector_id], 1, $mode);
```

`$address` is the picture: whatever writes there draws on the screen. A panel the kernel sends pixels to, such as one on SPI, also needs to be told what changed:

```php
$clip = new drmModeClip;
$clip->x2 = 64;
$clip->y2 = 64;
drmModeDirtyFB($fd, $fb, [$clip], 1);
```

`posix_open()` and `mmap()` come from [ext-posi](https://github.com/php-io-extensions/posi).

## Requirements

| | |
|---|---|
| OS | Linux |
| PHP | 8.4 or newer, NTS or ZTS |
| Library | libdrm 2.4.124 or newer |

Your user needs access to `/dev/dri/card*`: usually the `video` group.

## Installation

With [PIE](https://github.com/php/pie):

```bash
sudo apt install libdrm-dev pkg-config
pie install php-io-extensions/drm
```

From a checkout:

```bash
sudo apt install build-essential libdrm-dev pkg-config php8.4-dev
bash install-debian-trixie.sh
```

Check it with `php --ri drm`.

## API

[`stubs/`](stubs) declares everything and [SUPPORT.md](SUPPORT.md) lists it. Planes, atomic commits, cursors, gamma and leases are not bound. What PHP adds:

- **Errors.** A call that failed answers below 0, or null, and `drm_errno()` says why.
- **Structs are objects.** Their fields are PHP's own copies, so they stay readable after the native struct is freed.
- **Freeing.** As in C, you free what you got with the `drmModeFree…()` calls. Dropping the PHP object does not.
- **Arrays.** An array must hold as many elements as the call reads.

## Testing

```bash
composer install
php vendor/bin/pest
```

`DRM_CONNECTOR=SPI-1` also draws a test picture on that connector, and `DRM_WATCH=5` leaves it there for five seconds. It needs ext-posi and a console boot.

## License

MIT. libdrm is the distribution's own package.
