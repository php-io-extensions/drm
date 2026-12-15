#include "runtime.h"
#include "../stubs/device_arginfo.h"

#include <stdlib.h>

void phpdr_register_device(void)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

ZEND_FUNCTION(drm_errno)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(PHPDR_G(last_errno));
}

ZEND_FUNCTION(drmGetCap)
{
	zend_long fd_zl;
	int fd;
	zend_long capability;
	zval *value_ref;
	uint64_t value = 0;
	int result;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(capability)
		Z_PARAM_ZVAL(value_ref)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)) {
		RETURN_THROWS();
	}
	result = drmGetCap(fd, (uint64_t) capability, &value);
	PHPDR_FAILED(result != 0);
	if (result == 0) {
		ZEND_TRY_ASSIGN_REF_LONG(value_ref, (zend_long) value);
	}
	RETURN_LONG(result);
}

ZEND_FUNCTION(drmSetClientCap)
{
	zend_long fd_zl;
	int fd;
	zend_long capability;
	zend_long value;
	int result;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(capability)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)) {
		RETURN_THROWS();
	}
	result = drmSetClientCap(fd, (uint64_t) capability, (uint64_t) value);
	PHPDR_FAILED(result != 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(drmSetMaster)
{
	zend_long fd_zl;
	int fd;
	int result;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(fd_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)) {
		RETURN_THROWS();
	}
	result = drmSetMaster(fd);
	PHPDR_FAILED(result != 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(drmDropMaster)
{
	zend_long fd_zl;
	int fd;
	int result;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(fd_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)) {
		RETURN_THROWS();
	}
	result = drmDropMaster(fd);
	PHPDR_FAILED(result != 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(drmIsMaster)
{
	zend_long fd_zl;
	int fd;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(fd_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)) {
		RETURN_THROWS();
	}
	RETURN_LONG(drmIsMaster(fd));
}

ZEND_FUNCTION(drmPrimeHandleToFD)
{
	zend_long fd_zl;
	int fd;
	zend_long handle_zl;
	uint32_t handle;
	zend_long flags_zl;
	uint32_t flags;
	zval *prime_fd_ref;
	int prime_fd = 0;
	int result;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(handle_zl)
		Z_PARAM_LONG(flags_zl)
		Z_PARAM_ZVAL(prime_fd_ref)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)
		|| !phpdr_u32(handle_zl, 2, &handle)
		|| !phpdr_u32(flags_zl, 3, &flags)) {
		RETURN_THROWS();
	}
	result = drmPrimeHandleToFD(fd, handle, flags, &prime_fd);
	PHPDR_FAILED(result != 0);
	if (result == 0) {
		ZEND_TRY_ASSIGN_REF_LONG(prime_fd_ref, (zend_long) prime_fd);
	}
	RETURN_LONG(result);
}

ZEND_FUNCTION(drmPrimeFDToHandle)
{
	zend_long fd_zl;
	int fd;
	zend_long prime_fd_zl;
	int prime_fd;
	zval *handle_ref;
	uint32_t handle = 0;
	int result;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(prime_fd_zl)
		Z_PARAM_ZVAL(handle_ref)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)
		|| !phpdr_i32(prime_fd_zl, 2, &prime_fd)) {
		RETURN_THROWS();
	}
	result = drmPrimeFDToHandle(fd, prime_fd, &handle);
	PHPDR_FAILED(result != 0);
	if (result == 0) {
		ZEND_TRY_ASSIGN_REF_LONG(handle_ref, (zend_long) handle);
	}
	RETURN_LONG(result);
}

ZEND_FUNCTION(drmCloseBufferHandle)
{
	zend_long fd_zl;
	int fd;
	zend_long handle_zl;
	uint32_t handle;
	int result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(handle_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)
		|| !phpdr_u32(handle_zl, 2, &handle)) {
		RETURN_THROWS();
	}
	result = drmCloseBufferHandle(fd, handle);
	PHPDR_FAILED(result != 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(drmGetFormatName)
{
	zend_long format_zl;
	uint32_t format;
	char *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(format_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_u32(format_zl, 1, &format)) {
		RETURN_THROWS();
	}
	name = drmGetFormatName(format);
	if (name == NULL) {
		RETURN_NULL();
	}
	RETVAL_STRING(name);
	/* The caller owns the string. */
	free(name);
}
