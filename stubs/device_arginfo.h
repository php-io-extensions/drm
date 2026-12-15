/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 019e917fab103796acce18cc726d159cb8ce7d92 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drm_errno, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmGetCap, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, capability, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, value, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmSetClientCap, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, capability, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmSetMaster, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_drmDropMaster arginfo_drmSetMaster

#define arginfo_drmIsMaster arginfo_drmSetMaster

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmPrimeHandleToFD, 0, 4, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, handle, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, flags, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, prime_fd, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmPrimeFDToHandle, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, prime_fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, handle, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmCloseBufferHandle, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, handle, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmGetFormatName, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, format, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(drm_errno);
ZEND_FUNCTION(drmGetCap);
ZEND_FUNCTION(drmSetClientCap);
ZEND_FUNCTION(drmSetMaster);
ZEND_FUNCTION(drmDropMaster);
ZEND_FUNCTION(drmIsMaster);
ZEND_FUNCTION(drmPrimeHandleToFD);
ZEND_FUNCTION(drmPrimeFDToHandle);
ZEND_FUNCTION(drmCloseBufferHandle);
ZEND_FUNCTION(drmGetFormatName);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(drm_errno, arginfo_drm_errno)
	ZEND_FE(drmGetCap, arginfo_drmGetCap)
	ZEND_FE(drmSetClientCap, arginfo_drmSetClientCap)
	ZEND_FE(drmSetMaster, arginfo_drmSetMaster)
	ZEND_FE(drmDropMaster, arginfo_drmDropMaster)
	ZEND_FE(drmIsMaster, arginfo_drmIsMaster)
	ZEND_FE(drmPrimeHandleToFD, arginfo_drmPrimeHandleToFD)
	ZEND_FE(drmPrimeFDToHandle, arginfo_drmPrimeFDToHandle)
	ZEND_FE(drmCloseBufferHandle, arginfo_drmCloseBufferHandle)
	ZEND_FE(drmGetFormatName, arginfo_drmGetFormatName)
	ZEND_FE_END
};
