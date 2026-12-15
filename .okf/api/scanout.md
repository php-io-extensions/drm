---
type: API
title: Scanout
description: The calls from a connector to a picture on it, how results come back, and what is not bound.
resource: stubs/mode.stub.php
tags: [drm, kms, dumb-buffer, framebuffer]
status: draft
generated: { by: claude-opus/5.5, at: 2026-12-15T02:08:05-05:00 }
sources:
  - id: stub
    resource: stubs/mode.stub.php
    title: mode.stub.php
  - id: test
    resource: tests/ScanoutTest.php
    title: ScanoutTest.php
---

# Order

`drmModeGetResources` → `drmModeGetConnector` (its `modes`) → `drmModeConnectorGetPossibleCrtcs`: bit n is `drmModeRes::$crtcs[n]` → `drmModeCreateDumbBuffer` → `drmModeAddFB2` → `drmModeMapDumbBuffer`, whose offset goes to `mmap()` on the card's descriptor → `drmModeSetCrtc`.[^test] A connector's name is `drmModeGetConnectorTypeName()`, a dash and `connector_type_id`; card numbers change between boots.

# Results

An int call answers 0 or a negative number; a get answers null on failure. `drm_errno()` has the reason either way. An out parameter is written only on success.[^stub]

# Presenting

`drmModeDirtyFB` sends changed rectangles on a display the kernel pushes pixels to. One that scans memory out by itself may answer ENOSYS (38). The rectangle's `x2`, `y2` are exclusive.

Pi Zero 2 W, 240×240 ST7789 under `panel-mipi-dbi` at 32 MHz, `XRGB8888`: 120×120 rectangle 8.8 ms, whole buffer 34.6 ms.

# Not bound

Planes, atomic commits, properties, cursors, gamma, page flips and their events, leases.

[^stub]: mode.stub.php
[^test]: ScanoutTest.php
