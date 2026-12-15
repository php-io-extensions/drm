/*
 * drm: 1:1 bindings of libdrm's mode setting. Functions, structs and constants keep their C names.
 * Dropping the last PHP reference does not free the native struct.
 */

#include "runtime.h"
#include "ext/standard/info.h"

ZEND_DECLARE_MODULE_GLOBALS(drm)

static PHP_GINIT_FUNCTION(drm)
{
#if defined(COMPILE_DL_DRM) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	zend_hash_init(&drm_globals->boxes, 16, NULL, NULL, 1);
	drm_globals->last_errno = 0;
}

static PHP_GSHUTDOWN_FUNCTION(drm)
{
	zend_hash_destroy(&drm_globals->boxes);
}

PHP_MINIT_FUNCTION(drm)
{
#ifdef PHPDR_PROBES
	/* A probe build: env PHPDR_PROBE_OFF=<site id> turns that kept refusal off (tests/Probes). */
	REGISTER_BOOL_CONSTANT("PHPDR_PROBES", true, CONST_PERSISTENT);
#endif
	phpdr_register_constants(module_number);
	phpdr_register_device();
	phpdr_register_mode();

	return SUCCESS;
}

PHP_RINIT_FUNCTION(drm)
{
#if defined(COMPILE_DL_DRM) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	PHPDR_G(last_errno) = 0;
	return SUCCESS;
}

PHP_MINFO_FUNCTION(drm)
{
	php_info_print_table_start();
	php_info_print_table_row(2, "drm support", "enabled");
	php_info_print_table_row(2, "Version", PHP_DRM_VERSION);
	php_info_print_table_row(2, "libdrm (build)", PHP_LIBDRM_LIB_VERSION);
	php_info_print_table_end();
}

zend_module_entry drm_module_entry = {
	STANDARD_MODULE_HEADER,
	"drm",
	NULL,
	PHP_MINIT(drm),
	NULL,
	PHP_RINIT(drm),
	NULL,
	PHP_MINFO(drm),
	PHP_DRM_VERSION,
	PHP_MODULE_GLOBALS(drm),
	PHP_GINIT(drm),
	PHP_GSHUTDOWN(drm),
	NULL,
	STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_DRM
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(drm)
#endif
