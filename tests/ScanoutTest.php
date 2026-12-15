<?php

declare(strict_types=1);

// Draws on the connector env DRM_CONNECTOR names. It needs the right to set modes: a console boot.

it('shows a buffer on a connector and sends a changed rectangle', function (): void {
    [$fd, $connector] = namedConnector();
    expect(drmIsMaster($fd))->toBe(1, 'another program, such as a desktop, holds the card');
    $resources = drmModeGetResources($fd);
    $possible = drmModeConnectorGetPossibleCrtcs($fd, $connector);
    $crtc_id = $resources->crtcs[strlen(decbin($possible & -$possible)) - 1];
    $mode = $connector->modes[0];
    [$width, $height] = [$mode->hdisplay, $mode->vdisplay];

    expect(drmModeCreateDumbBuffer($fd, $width, $height, 32, 0, $handle, $pitch, $size))->toBe(0)
        ->and(drmModeAddFB2($fd, $width, $height, DRM_FORMAT_XRGB8888, [$handle, 0, 0, 0], [$pitch, 0, 0, 0], [0, 0, 0, 0], $fb, 0))->toBe(0)
        ->and(drmModeMapDumbBuffer($fd, $handle, $offset))->toBe(0);
    $address = mmap(0, $size, PROT_READ | PROT_WRITE, MAP_SHARED, $fd, $offset);

    $row = static fn (int $color): string => str_repeat(pack('V', $color), $width);
    for ($y = 0; $y < $height; $y++) {
        posi_mem_write($address, $row([0xFF0000, 0x00FF00, 0x0000FF][intdiv($y * 3, $height)]), $y * $pitch);
    }
    expect(drmModeSetCrtc($fd, $crtc_id, $fb, 0, 0, [$connector->connector_id], 1, $mode))->toBe(0);

    $shown = drmModeGetCrtc($fd, $crtc_id);
    expect($shown->buffer_id)->toBe($fb)->and($shown->mode_valid)->toBe(1)->and($shown->mode->hdisplay)->toBe($width);
    drmModeFreeCrtc($shown);

    // A white square in the middle, and only that rectangle sent.
    [$left, $top, $side] = [intdiv($width, 4), intdiv($height, 4), intdiv($height, 2)];
    for ($y = $top; $y < $top + $side; $y++) {
        posi_mem_write($address, str_repeat("\xFF\xFF\xFF\0", $side), $y * $pitch + $left * 4);
    }
    $clip = new drmModeClip;
    [$clip->x1, $clip->y1, $clip->x2, $clip->y2] = [$left, $top, $left + $side, $top + $side];
    $start = hrtime(true);
    $sent = drmModeDirtyFB($fd, $fb, [$clip], 1);
    $region = (hrtime(true) - $start) / 1e6;
    // A display that scans its memory out by itself has nothing to send and answers ENOSYS.
    expect($sent === 0 || drm_errno() === 38)->toBeTrue('errno '.drm_errno());
    $start = hrtime(true);
    drmModeDirtyFB($fd, $fb, null, 0);
    fprintf(STDERR, "%dx%d: rectangle %.1f ms, whole %.1f ms\n", $width, $height, $region, (hrtime(true) - $start) / 1e6);
    sleep((int) getenv('DRM_WATCH'));

    munmap($address, $size);
    expect(drmModeRmFB($fd, $fb))->toBe(0)->and(drmModeDestroyDumbBuffer($fd, $handle))->toBe(0);
    drmModeFreeConnector($connector);
    drmModeFreeResources($resources);
    posix_close($fd);
});
