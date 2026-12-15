<?php

/** @generate-class-entries */

/** The errno of the last call in this thread that failed; 0 until one does. */
function drm_errno(): int {}

/** Get a capability of the device (DRM_CAP_*). */
function drmGetCap(int $fd, int $capability, ?int &$value): int {}

/** Tell the kernel what this client supports (DRM_CLIENT_CAP_*). */
function drmSetClientCap(int $fd, int $capability, int $value): int {}

/** Become the one client that may set modes. */
function drmSetMaster(int $fd): int {}

/** Give mode setting up. */
function drmDropMaster(int $fd): int {}

/** Whether this client may set modes. */
function drmIsMaster(int $fd): int {}

/** Make a DMA-BUF file descriptor of a buffer handle. */
function drmPrimeHandleToFD(int $fd, int $handle, int $flags, ?int &$prime_fd): int {}

/** Make a buffer handle of a DMA-BUF file descriptor. */
function drmPrimeFDToHandle(int $fd, int $prime_fd, ?int &$handle): int {}

/** Close a buffer handle. */
function drmCloseBufferHandle(int $fd, int $handle): int {}

/** The name of a format code, such as XR24; null for one libdrm cannot name. */
function drmGetFormatName(int $format): ?string {}
