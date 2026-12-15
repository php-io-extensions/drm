---
type: Runbook
title: Build, install, test
description: Install script, the live connector test and probe builds.
resource: install-debian-trixie.sh
tags: [drm, build, linux]
status: draft
generated: { by: claude-opus/5.5, at: 2026-12-15T02:08:05-05:00 }
sources:
  - id: src
    resource: install-debian-trixie.sh
    title: install-debian-trixie.sh
---

# Overview

`bash install-debian-trixie.sh` builds for the `php` on `PATH`, fails on a warning from `src/`, installs and enables the module.[^src]

`composer install`, then `php vendor/bin/pest`. The card tests need ext-posi and a readable `/dev/dri/card*`.

- **`DRM_CONNECTOR=SPI-1`**: draws on that connector. It needs a console boot; a desktop holds the card. `DRM_WATCH=5` keeps the picture five seconds.
- **Probes**: configure with `--enable-drm-probes`. env `PHPDR_PROBE_OFF=drm-null-handle` then turns the refusal off. Never ship that build.

[^src]: installer
