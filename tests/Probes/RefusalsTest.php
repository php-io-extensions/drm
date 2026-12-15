<?php

declare(strict_types=1);

// The kept refusal, with its check on and then off: off, the call ends the process.

beforeEach(fn () => requireProbeBuild());

it('refuses a connector that holds NULL, which libdrm reads from', function (): void {
    $code = 'drmModeConnectorGetPossibleCrtcs(0, drmModeConnector::fromPointer(0));';
    $kept = child($code);
    $off = child($code, 'drm-null-handle');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: drmModeConnectorGetPossibleCrtcs(): Argument #2 ($connector) holds NULL: it was freed, or made from address 0')
        ->and($off['survived'])->toBeFalse()
        ->and($off['signal'])->toBeIn([PROBE_SIGABRT, PROBE_SIGSEGV]);
});
