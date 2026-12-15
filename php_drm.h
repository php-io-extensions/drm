#ifndef PHP_DRM_H
#define PHP_DRM_H

extern zend_module_entry drm_module_entry;
#define phpext_drm_ptr &drm_module_entry

#define PHP_DRM_VERSION "0.11.0"

#if defined(ZTS) && defined(COMPILE_DL_DRM)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif
