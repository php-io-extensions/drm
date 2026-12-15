# Security Policy

## Supported versions

ext-drm is pre-1.0. No 0.x release receives security fixes or advisories; fixes land in the
next release line. Security support starts with 1.0.

| Version | Security fixes |
|---------|----------------|
| < 1.0   | No             |

## Reporting a vulnerability

Please don't open a public issue for a security problem.

Report it privately through GitHub: the **Report a vulnerability** button on the
[php-io-extensions/drm](https://github.com/php-io-extensions/drm) repository's **Security** tab.
If that isn't available, email **info@projectsaturnstudios.com**.

Include what you found, the affected version, your platform, PHP build (NTS or ZTS) and the
kernel version (`uname -r`), and the smallest PHP script that shows it. Reports are read
and weighed for the release line in development; before 1.0 there is no response-time commitment.

A defect in libdrm itself belongs with [libdrm](https://gitlab.freedesktop.org/mesa/drm).

## Security model

ext-drm passes what PHP gives it to libdrm. The permissions on `/dev/dri/card*` decide who may use a card, and
the kernel lets one program at a time set modes.

- **Addresses are trusted.** `fromPointer()` on a handle class takes a native address as an integer. Never
  take one from outside the program.
- **Freed handles are refused** where libdrm would read through them.
