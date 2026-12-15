<?php

declare(strict_types=1);

if (! extension_loaded('drm')) {
    throw new RuntimeException('The drm extension is not loaded; run bash install-debian-trixie.sh');
}

const PROBE_SIGABRT = 6;
const PROBE_SIGSEGV = 11;

/** Opens a card through ext-posi, or skips the test. */
function card(string $path): int
{
    if (! function_exists('posix_open')) {
        test()->markTestSkipped('needs ext-posi to open a card');
    }
    $fd = posix_open($path, O_RDWR | O_CLOEXEC);
    expect($fd)->toBeGreaterThan(0, "{$path} did not open");

    return $fd;
}

/** The first card that sets modes, or a skipped test. */
function anyCard(): int
{
    foreach (glob('/dev/dri/card*') as $path) {
        $fd = card($path);
        if (drmIsKMS($fd) === 1) {
            return $fd;
        }
        posix_close($fd);
    }
    test()->markTestSkipped('this machine has no card that sets modes');
}

/**
 * The connector env DRM_CONNECTOR names, such as SPI-1, on whichever card has it, or a skipped test.
 *
 * @return array{0: int, 1: drmModeConnector}
 */
function namedConnector(): array
{
    $name = getenv('DRM_CONNECTOR') ?: test()->markTestSkipped('set DRM_CONNECTOR to a connector this test may draw on, such as SPI-1');

    foreach (glob('/dev/dri/card*') as $path) {
        $fd = card($path);
        $resources = drmModeGetResources($fd);
        foreach ($resources->connectors ?? [] as $id) {
            $connector = drmModeGetConnector($fd, $id);
            if (drmModeGetConnectorTypeName($connector->connector_type).'-'.$connector->connector_type_id === $name) {
                return [$fd, $connector];
            }
            drmModeFreeConnector($connector);
        }
        posix_close($fd);
    }
    throw new RuntimeException("no card has a connector {$name}");
}

/** Skips a tests/Probes test unless ext-drm is a probe build (--enable-drm-probes). */
function requireProbeBuild(): void
{
    if (! defined('PHPDR_PROBES')) {
        test()->markTestSkipped('ext-drm is not a probe build (configure --enable-drm-probes): PHPDR_PROBES is undefined');
    }
}

/** Absolute path of the drm.so this process loaded. */
function drmSo(): string
{
    if (preg_match('#\s(/\S*drm\.so)$#m', (string) file_get_contents('/proc/self/maps'), $match) === 1) {
        return $match[1];
    }

    throw new RuntimeException('drm.so is not in /proc/self/maps');
}

/**
 * Runs $code in a child PHP with the same drm.so. $siteOff names the kept refusal to turn off, on a
 * probe build; null keeps every one.
 *
 * @return array{signal: ?int, threw: ?string, survived: bool, stderr: string}
 */
function child(string $code, ?string $siteOff = null): array
{
    $script = <<<PHP
    <?php
    declare(strict_types=1);
    try {
    {$code}
    } catch (Throwable \$t) {
        echo "REFUSED ", get_class(\$t), ': ', \$t->getMessage(), "\\n";
    }
    echo "SURVIVED\\n";
    PHP;

    $file = tempnam(sys_get_temp_dir(), 'drm-child');
    file_put_contents($file, $script);

    $env = getenv();
    unset($env['PHPDR_PROBE_OFF']);
    if (! is_null($siteOff)) {
        $env['PHPDR_PROBE_OFF'] = $siteOff;
    }

    $process = proc_open([PHP_BINARY, '-n', '-d', 'extension='.drmSo(), $file],
        [0 => ['file', '/dev/null', 'r'], 1 => ['pipe', 'w'], 2 => ['pipe', 'w']], $pipes, null, $env);
    $stdout = (string) stream_get_contents($pipes[1]);
    $stderr = (string) stream_get_contents($pipes[2]);
    while (($status = proc_get_status($process))['running']) {
        usleep(10_000);
    }
    proc_close($process);
    unlink($file);

    return [
        'signal' => $status['signaled'] ? $status['termsig'] : null,
        'threw' => preg_match('/^REFUSED (.*)$/m', $stdout, $m) === 1 ? $m[1] : null,
        'survived' => str_contains($stdout, "SURVIVED\n"),
        'stderr' => $stderr,
    ];
}
