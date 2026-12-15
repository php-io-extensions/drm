<?php

declare(strict_types=1);

it('reads a card: its ids, connectors, encoders and CRTCs, whose fields outlive the native structs', function (): void {
    $fd = anyCard();
    $resources = drmModeGetResources($fd);

    expect($resources->connectors)->toHaveCount($resources->count_connectors)
        ->and($resources->crtcs)->toHaveCount($resources->count_crtcs)
        ->and($resources->count_crtcs)->toBeGreaterThan(0)
        ->and($resources->max_width)->toBeGreaterThan(0);

    foreach ($resources->connectors as $id) {
        $connector = drmModeGetConnectorCurrent($fd, $id);
        expect($connector->connector_id)->toBe($id)
            ->and($connector->modes)->toHaveCount($connector->count_modes)
            ->and($connector->props)->toHaveCount($connector->count_props)
            ->and($connector->prop_values)->toHaveCount($connector->count_props)
            ->and(drmModeConnectorGetPossibleCrtcs($fd, $connector))->toBeGreaterThan(0);

        foreach ($connector->encoders as $encoder_id) {
            $encoder = drmModeGetEncoder($fd, $encoder_id);
            expect($encoder->encoder_id)->toBe($encoder_id);
            drmModeFreeEncoder($encoder);
        }
        drmModeFreeConnector($connector);
        expect($connector->pointer())->toBe(0)->and($connector->connector_id)->toBe($id);
    }

    $crtc = drmModeGetCrtc($fd, $resources->crtcs[0]);
    expect($crtc->crtc_id)->toBe($resources->crtcs[0])->and($crtc->mode)->toBeInstanceOf(drmModeModeInfo::class);
    drmModeFreeCrtc($crtc);
    drmModeFreeResources($resources);
    posix_close($fd);
});

it('creates a dumb buffer, maps it, shares it by descriptor and destroys it', function (): void {
    $fd = anyCard();

    expect(drmGetCap($fd, DRM_CAP_DUMB_BUFFER, $dumb))->toBe(0)
        ->and($dumb)->toBe(1)
        ->and(drmModeCreateDumbBuffer($fd, 64, 32, 32, 0, $handle, $pitch, $size))->toBe(0)
        ->and($pitch)->toBeGreaterThanOrEqual(256)
        ->and($size)->toBeGreaterThanOrEqual($pitch * 32)
        ->and(drmModeMapDumbBuffer($fd, $handle, $offset))->toBe(0);

    $address = mmap(0, $size, PROT_READ | PROT_WRITE, MAP_SHARED, $fd, $offset);
    posi_mem_write($address, 'painted');
    expect(posi_mem_read($address, 7))->toBe('painted')
        ->and(munmap($address, $size))->toBe(0)
        ->and(drmPrimeHandleToFD($fd, $handle, DRM_CLOEXEC | DRM_RDWR, $shared))->toBe(0)
        ->and(drmPrimeFDToHandle($fd, $shared, $again))->toBe(0)
        ->and($again)->toBe($handle)
        ->and(posix_close($shared))->toBe(0)
        ->and(drmModeDestroyDumbBuffer($fd, $handle))->toBe(0);
    posix_close($fd);
});
