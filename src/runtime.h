#ifndef PHPDR_RUNTIME_H
#define PHPDR_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include "php.h"
#include "php_drm.h"

#include <xf86drm.h>
#include <xf86drmMode.h>
#include <drm_fourcc.h>

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdint.h>
#include <string.h>

ZEND_BEGIN_MODULE_GLOBALS(drm)
	HashTable boxes; /* (native address, class) => zend_object*, live handles only, not refcounted */
	int last_errno;
ZEND_END_MODULE_GLOBALS(drm)

ZEND_EXTERN_MODULE_GLOBALS(drm)
#define PHPDR_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(drm, v)

/* Keeps errno for drm_errno() when a call answered failure. Directly after the native call: libdrm
 * leaves errno set also where it answers -errno. */
#define PHPDR_FAILED(failed) do { if (failed) { PHPDR_G(last_errno) = errno; } } while (0)

void phpdr_handle_setup(zend_class_entry *ce);

/* Copies a native struct's fields into the new handle's readonly properties. */
typedef void (*phpdr_fill)(zval *rv, const void *ptr);

/* The PHP object holding ptr, or a new one of class ce, filled. NULL ptr → null. */
void phpdr_box(zval *rv, void *ptr, zend_class_entry *ce, phpdr_fill fill);
void *phpdr_handle_ptr(zval *zv);
/* Clears the handle after libdrm freed the struct. Its properties are PHP's own copies and stay. */
void phpdr_released(zval *zv);
/* The native pointer of a handle parameter for a call that dereferences it. A ValueError when the
 * handle holds NULL; the caller checks EG(exception). */
void *phpdr_live(zval *zv, uint32_t arg_num);

/* A PHP int as the C integer type the parameter has: false, with a ValueError, when it does not fit. */
bool phpdr_i32(zend_long value, uint32_t arg_num, int *out);
bool phpdr_u32(zend_long value, uint32_t arg_num, uint32_t *out);

/* Copies the first count ints of a PHP array for a call that reads count of them. A null array is a
 * NULL pointer. The caller frees *out with phpdr_free_array(). */
bool phpdr_u32s_in(zval *array, uint32_t arg_num, size_t count, uint32_t **out);
void phpdr_free_array(void *array);
/* Whether the array holds the count elements libdrm will read; a ValueError when not. */
bool phpdr_array_holds(zval *array, uint32_t arg_num, size_t count);

/* One unsigned 16- or 32-bit field of a value struct, and the property that mirrors it. */
typedef struct {
	const char *name;
	size_t offset;
	size_t size;
} phpdr_field;

#define PHPDR_FIELD(type, field) { #field, offsetof(type, field), sizeof(((type *) 0)->field) }

void phpdr_fields_out(zend_object *obj, const phpdr_field *fields, size_t count, const void *from);
/* False, with an exception, when a property does not fit its field. */
bool phpdr_fields_in(zend_object *obj, uint32_t arg_num, const phpdr_field *fields, size_t count, void *to);

#define PHPDR_SET_LONG(rv, field, value) \
	zend_update_property_long(Z_OBJCE_P(rv), Z_OBJ_P(rv), field, sizeof(field) - 1, (zend_long) (value))
/* A C array field as a PHP list of ints. */
#define PHPDR_SET_LIST(rv, field, array, count) do { \
		zval phpdr_list_; \
		array_init(&phpdr_list_); \
		for (int phpdr_i_ = 0; phpdr_i_ < (int) (count); phpdr_i_++) { \
			add_next_index_long(&phpdr_list_, (zend_long) (array)[phpdr_i_]); \
		} \
		phpdr_set(rv, field, &phpdr_list_); \
	} while (0)
/* Sets a property and gives up the caller's reference to value. */
void phpdr_set(zval *rv, const char *field, zval *value);

#ifdef PHPDR_PROBES
bool phpdr_probe_off(const char *id);
# define PHPDR_PROBE_OFF(id) phpdr_probe_off(id)
#else
# define PHPDR_PROBE_OFF(id) 0
#endif

/* __construct (private, empty), pointer() and fromPointer() for a handle class. fromPointer(0)
 * answers a handle that holds NULL and has no fields. Any other address is trusted. */
#define PHPDR_HANDLE_METHODS(cls) \
	ZEND_METHOD(cls, __construct) { ZEND_PARSE_PARAMETERS_NONE(); } \
	ZEND_METHOD(cls, pointer) { ZEND_PARSE_PARAMETERS_NONE(); RETURN_LONG((zend_long) (uintptr_t) phpdr_handle_ptr(ZEND_THIS)); } \
	ZEND_METHOD(cls, fromPointer) { zend_long p; ZEND_PARSE_PARAMETERS_START(1, 1) Z_PARAM_LONG(p) ZEND_PARSE_PARAMETERS_END(); \
		if (p == 0) { object_init_ex(return_value, phpdr_ce_##cls); return; } \
		phpdr_box(return_value, (void *) (uintptr_t) p, phpdr_ce_##cls, phpdr_fill_##cls); }

void phpdr_register_constants(int module_number);
void phpdr_register_device(void);
void phpdr_register_mode(void);

#endif
