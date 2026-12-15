<?php

/** @generate-class-entries */

/**
 * What a card has: the ids of its framebuffers, CRTCs, connectors and encoders.
 *
 * @strict-properties
 * @not-serializable
 */
final class drmModeRes
{
    public readonly int $count_fbs;
    /** @var list<int> */
    public readonly array $fbs;
    public readonly int $count_crtcs;
    /** @var list<int> */
    public readonly array $crtcs;
    public readonly int $count_connectors;
    /** @var list<int> */
    public readonly array $connectors;
    public readonly int $count_encoders;
    /** @var list<int> */
    public readonly array $encoders;
    public readonly int $min_width;
    public readonly int $max_width;
    public readonly int $min_height;
    public readonly int $max_height;

    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * One display mode: its size and timings.
 *
 * @strict-properties
 */
final class drmModeModeInfo
{
    public int $clock = 0;
    public int $hdisplay = 0;
    public int $hsync_start = 0;
    public int $hsync_end = 0;
    public int $htotal = 0;
    public int $hskew = 0;
    public int $vdisplay = 0;
    public int $vsync_start = 0;
    public int $vsync_end = 0;
    public int $vtotal = 0;
    public int $vscan = 0;
    public int $vrefresh = 0;
    public int $flags = 0;
    public int $type = 0;
    public string $name = "";
}

/**
 * A rectangle of a framebuffer, from x1, y1 up to but not including x2, y2.
 *
 * @strict-properties
 */
final class drmModeClip
{
    public int $x1 = 0;
    public int $y1 = 0;
    public int $x2 = 0;
    public int $y2 = 0;
}

/**
 * What reads a framebuffer out to a display.
 *
 * @strict-properties
 * @not-serializable
 */
final class drmModeCrtc
{
    public readonly int $crtc_id;
    public readonly int $buffer_id;
    public readonly int $x;
    public readonly int $y;
    public readonly int $width;
    public readonly int $height;
    public readonly int $mode_valid;
    public readonly drmModeModeInfo $mode;
    public readonly int $gamma_size;

    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * What turns a CRTC's pixels into a connector's signal.
 *
 * @strict-properties
 * @not-serializable
 */
final class drmModeEncoder
{
    public readonly int $encoder_id;
    public readonly int $encoder_type;
    public readonly int $crtc_id;
    public readonly int $possible_crtcs;
    public readonly int $possible_clones;

    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * Where a display is attached, and the modes that display has.
 *
 * @strict-properties
 * @not-serializable
 */
final class drmModeConnector
{
    public readonly int $connector_id;
    public readonly int $encoder_id;
    public readonly int $connector_type;
    public readonly int $connector_type_id;
    public readonly int $connection;
    public readonly int $mmWidth;
    public readonly int $mmHeight;
    public readonly int $subpixel;
    public readonly int $count_modes;
    /** @var list<drmModeModeInfo> */
    public readonly array $modes;
    public readonly int $count_props;
    /** @var list<int> */
    public readonly array $props;
    /** @var list<int> */
    public readonly array $prop_values;
    public readonly int $count_encoders;
    /** @var list<int> */
    public readonly array $encoders;

    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** Whether the device can set modes: 1 or 0. */
function drmIsKMS(int $fd): int {}

/** Get the ids of everything the card has. */
function drmModeGetResources(int $fd): ?drmModeRes {}

/** Free what drmModeGetResources() answered. */
function drmModeFreeResources(drmModeRes $ptr): void {}

/** Get a connector, probing the display behind it. */
function drmModeGetConnector(int $fd, int $connectorId): ?drmModeConnector {}

/** Get a connector as it is known now, with no probe. */
function drmModeGetConnectorCurrent(int $fd, int $connector_id): ?drmModeConnector {}

/** Free a connector. */
function drmModeFreeConnector(drmModeConnector $ptr): void {}

/** The CRTCs a connector can use, one bit for each position in drmModeRes::$crtcs; 0 on failure. */
function drmModeConnectorGetPossibleCrtcs(int $fd, drmModeConnector $connector): int {}

/** The name of a connector type, such as DSI; null for one libdrm does not know. */
function drmModeGetConnectorTypeName(int $connector_type): ?string {}

/** Get an encoder. */
function drmModeGetEncoder(int $fd, int $encoder_id): ?drmModeEncoder {}

/** Free an encoder. */
function drmModeFreeEncoder(drmModeEncoder $ptr): void {}

/** Get a CRTC and the mode it is in. */
function drmModeGetCrtc(int $fd, int $crtcId): ?drmModeCrtc {}

/** Free a CRTC. */
function drmModeFreeCrtc(drmModeCrtc $ptr): void {}

/** Show a framebuffer on connectors, given by id, in a mode; framebuffer 0 and a null mode turn the CRTC off. */
function drmModeSetCrtc(int $fd, int $crtcId, int $bufferId, int $x, int $y, ?array $connectors, int $count, ?drmModeModeInfo $mode): int {}

/** Make a framebuffer of buffers in a format (DRM_FORMAT_*). Each array holds four ints, 0 for an unused plane. */
function drmModeAddFB2(int $fd, int $width, int $height, int $pixel_format, array $bo_handles, array $pitches, array $offsets, ?int &$buf_id, int $flags): int {}

/** Remove a framebuffer; a CRTC showing it is turned off. */
function drmModeRmFB(int $fd, int $bufferId): int {}

/** Tell the kernel which parts of a framebuffer changed, as drmModeClip objects; none means all of it. */
function drmModeDirtyFB(int $fd, int $bufferId, ?array $clips, int $num_clips): int {}

/** Create a buffer the CPU can write. The kernel answers its handle, pitch and size. */
function drmModeCreateDumbBuffer(int $fd, int $width, int $height, int $bpp, int $flags, ?int &$handle, ?int &$pitch, ?int &$size): int {}

/** Destroy a dumb buffer. */
function drmModeDestroyDumbBuffer(int $fd, int $handle): int {}

/** Get the offset that maps a dumb buffer with mmap() on the device's descriptor. */
function drmModeMapDumbBuffer(int $fd, int $handle, ?int &$offset): int {}
