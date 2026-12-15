<?php

declare(strict_types=1);

/** Writes SUPPORT.md from libdrm's installed xf86drmMode.h: every mode-setting call it declares, and whether a stub binds it. */
$path = $argv[1] ?? '/usr/include/xf86drmMode.h';
$header = (string) preg_replace('#/\*.*?\*/#s', '', (string) file_get_contents($path));
// Declarations only: a name after a type, outside any body.
preg_match_all('/^(?:extern\s+)?(?:const\s+)?\w+\s*\*?\s*\n?(drm\w+)\s*\(/m', $header, $declared);
$declared = array_values(array_unique($declared[1]));

$mode = (string) file_get_contents(__DIR__.'/../stubs/mode.stub.php');
$device = (string) file_get_contents(__DIR__.'/../stubs/device.stub.php');
preg_match_all('/^function (\w+)\(/m', $mode, $bound);
preg_match_all('/^function (drm[A-Z]\w+)\(/m', $device, $fromDevice);

if (array_diff($bound[1], $declared) !== []) {
    fwrite(STDERR, 'a stub names '.implode(', ', array_diff($bound[1], $declared)).", which {$path} does not declare\n");
    exit(1);
}

$line = sprintf('%d of %d functions in `xf86drmMode.h` (%.1f%%)', count($bound[1]), count($declared), 100 * count($bound[1]) / count($declared));
$table = implode('', array_map(fn (string $name): string => "| `{$name}` | ".(in_array($name, $bound[1], true) ? 'bound' : 'not bound')." |\n", $declared));
$device = implode('', array_map(fn (string $name): string => "* `{$name}`\n", $fromDevice[1]));
file_put_contents(__DIR__.'/../SUPPORT.md', "# libdrm support\n\n{$line}, and ".count($fromDevice[1])." from `xf86drm.h`.\n\n## `xf86drmMode.h`\n\n| Name | |\n| --- | --- |\n{$table}\n## Bound from `xf86drm.h`\n\n{$device}");
echo $line, "\n";
