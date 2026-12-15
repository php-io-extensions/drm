PHP_ARG_ENABLE([drm],
  [whether to enable drm support],
  [AS_HELP_STRING([--enable-drm], [Enable the libdrm bindings])],
  [no])

PHP_ARG_ENABLE([drm-probes],
  [whether to build the drm probe switch],
  [AS_HELP_STRING([--enable-drm-probes],
    [Build the PHPDR_PROBE_OFF switch that tests/Probes drives: env PHPDR_PROBE_OFF=<site id> turns that kept refusal off. Never for a release build])],
  [no],
  [no])

if test "$PHP_DRM" != "no"; then
  if test "$PHP_DRM_PROBES" != "no"; then
    AC_DEFINE([PHPDR_PROBES], [1], [Kept refusal sites can be turned off through env PHPDR_PROBE_OFF])
  fi

  dnl libdrm 2.4.125 is the floor: Ubuntu 24.04 ships it. The library is the distribution's.
  PKG_CHECK_MODULES([LIBDRM], [libdrm >= 2.4.125])
  PHP_EVAL_INCLINE([$LIBDRM_CFLAGS])
  PHP_EVAL_LIBLINE([$LIBDRM_LIBS], [DRM_SHARED_LIBADD])
  PHP_SUBST([DRM_SHARED_LIBADD])

  LIBDRM_VERSION=`$PKG_CONFIG --modversion libdrm`
  AC_DEFINE_UNQUOTED([PHP_LIBDRM_LIB_VERSION], ["$LIBDRM_VERSION"], [libdrm version this build linked])

  PHP_NEW_EXTENSION([drm],
    [src/drm.c src/runtime.c src/constants.c src/device.c src/mode.c],
    [$ext_shared],, [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1 -Wall -Wextra])
  PHP_ADD_BUILD_DIR([$ext_builddir/src])
fi
