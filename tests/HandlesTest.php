<?php

declare(strict_types=1);

it('makes a handle that holds nothing from address 0, and frees it as a no-op', function (string $class, string $free): void {
    $handle = $class::fromPointer(0);

    expect($handle->pointer())->toBe(0);
    $free($handle);
    expect($handle->pointer())->toBe(0);
})->with([
    [drmModeRes::class, 'drmModeFreeResources'],
    [drmModeConnector::class, 'drmModeFreeConnector'],
    [drmModeEncoder::class, 'drmModeFreeEncoder'],
    [drmModeCrtc::class, 'drmModeFreeCrtc'],
]);

it('cannot be made, copied or serialized by PHP code', function (): void {
    expect(fn () => new drmModeRes)->toThrow(Error::class)
        ->and(fn () => clone drmModeRes::fromPointer(0))->toThrow(Error::class)
        ->and(fn () => serialize(drmModeRes::fromPointer(0)))->toThrow(Exception::class);
});

it('keeps errno when a call fails', function (): void {
    expect(drmModeGetResources(-1))->toBeNull()
        ->and(drm_errno())->toBe(9)
        ->and(drmModeRmFB(-1, 1))->toBeLessThan(0);
});

it('refuses an array shorter than the call reads, and an element that does not fit', function (): void {
    $id = null;

    expect(fn () => drmModeAddFB2(-1, 8, 8, DRM_FORMAT_XRGB8888, [1], [32, 0, 0, 0], [0, 0, 0, 0], $id, 0))
        ->toThrow(ValueError::class, 'Argument #5 ($bo_handles) must hold at least 4 elements, 1 given')
        ->and(fn () => drmModeDirtyFB(-1, 1, [new drmModeClip], 2))->toThrow(ValueError::class, 'at least 2 elements')
        ->and(fn () => drmModeDirtyFB(-1, 1, [1], 1))->toThrow(TypeError::class, 'must hold elements of type drmModeClip')
        ->and(fn () => drmModeSetCrtc(-1, 1, 1, 0, 0, ['a'], 1, null))->toThrow(TypeError::class, 'elements of type int');

    $clip = new drmModeClip;
    $clip->x2 = 65536;
    expect(fn () => drmModeDirtyFB(-1, 1, [$clip], 1))->toThrow(ValueError::class, 'property $x2 does not fit its 2-byte field');

    $mode = new drmModeModeInfo;
    $mode->name = str_repeat('m', 32);
    expect(fn () => drmModeSetCrtc(-1, 1, 1, 0, 0, null, 0, $mode))->toThrow(ValueError::class, 'property $name must be shorter than 32 bytes');
});

it('names formats and connector types as libdrm does', function (): void {
    expect(drmGetFormatName(DRM_FORMAT_XRGB8888))->toBe('XR24')
        ->and(drmGetFormatName(DRM_FORMAT_RGB565))->toBe('RG16')
        ->and(drmModeGetConnectorTypeName(DRM_MODE_CONNECTOR_DSI))->toBe('DSI')
        ->and(drmModeGetConnectorTypeName(DRM_MODE_CONNECTOR_SPI))->toBe('SPI')
        ->and(drmModeGetConnectorTypeName(9999))->toBeNull();
});
