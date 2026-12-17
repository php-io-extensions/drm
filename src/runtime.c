#include "runtime.h"

#include <stdlib.h>

typedef struct {
	void *ptr; /* the native struct; NULL once freed, or from fromPointer(0) */
	zend_object std;
} phpdr_handle;

typedef struct {
	void *ptr;
	zend_class_entry *ce;
} phpdr_box_key;

static zend_object_handlers phpdr_handlers;

static zend_always_inline phpdr_handle *phpdr_handle_from(zend_object *obj)
{
	return (phpdr_handle *) ((char *) obj - XtOffsetOf(phpdr_handle, std));
}

static zend_object *phpdr_create_object(zend_class_entry *ce)
{
	phpdr_handle *intern = zend_object_alloc(sizeof(phpdr_handle), ce);

	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->ptr = NULL;

	return &intern->std;
}

static void phpdr_forget(phpdr_handle *intern)
{
	phpdr_box_key key = { intern->ptr, intern->std.ce };

	if (intern->ptr != NULL
		&& zend_hash_str_find_ptr(&PHPDR_G(boxes), (const char *) &key, sizeof(key)) == &intern->std) {
		zend_hash_str_del(&PHPDR_G(boxes), (const char *) &key, sizeof(key));
	}
	intern->ptr = NULL;
}

static void phpdr_free_object(zend_object *object)
{
	phpdr_forget(phpdr_handle_from(object));
	zend_object_std_dtor(object);
}

void phpdr_handle_setup(zend_class_entry *ce)
{
	memcpy(&phpdr_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	phpdr_handlers.offset = XtOffsetOf(phpdr_handle, std);
	phpdr_handlers.free_obj = phpdr_free_object;
	phpdr_handlers.clone_obj = NULL;
	ce->create_object = phpdr_create_object;
	ce->default_object_handlers = &phpdr_handlers;
}

void phpdr_box(zval *rv, void *ptr, zend_class_entry *ce, phpdr_fill fill)
{
	phpdr_box_key key = { ptr, ce };
	zend_object *existing;

	if (ptr == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	existing = zend_hash_str_find_ptr(&PHPDR_G(boxes), (const char *) &key, sizeof(key));
	if (existing != NULL) {
		ZVAL_OBJ_COPY(rv, existing);
		return;
	}
	object_init_ex(rv, ce);
	phpdr_handle_from(Z_OBJ_P(rv))->ptr = ptr;
	zend_hash_str_update_ptr(&PHPDR_G(boxes), (const char *) &key, sizeof(key), Z_OBJ_P(rv));
	fill(rv, ptr);
}

void *phpdr_handle_ptr(zval *zv)
{
	return phpdr_handle_from(Z_OBJ_P(zv))->ptr;
}

void phpdr_released(zval *zv)
{
	phpdr_forget(phpdr_handle_from(Z_OBJ_P(zv)));
}

void *phpdr_live(zval *zv, uint32_t arg_num)
{
	void *ptr = phpdr_handle_ptr(zv);

	if (!PHPDR_PROBE_OFF("drm-null-handle") && ptr == NULL) {
		zend_argument_value_error(arg_num, "holds NULL: it was freed, or made from address 0"); /* binding:drm-null-handle */
	}
	return ptr;
}

bool phpdr_i32(zend_long value, uint32_t arg_num, int *out)
{
	if (value < INT_MIN || value > INT_MAX) {
		zend_argument_value_error(arg_num, "must be between %d and %d", INT_MIN, INT_MAX);
		return false;
	}
	*out = (int) value;
	return true;
}

/* Whether a PHP int is outside a uint32_t. Where a PHP int is 32 bits it holds every one by its bits. */
static bool phpdr_past_u32(zend_long value)
{
#if SIZEOF_ZEND_LONG > 4
	return value < 0 || value > (zend_long) UINT32_MAX;
#else
	(void) value;
	return false;
#endif
}

bool phpdr_u32(zend_long value, uint32_t arg_num, uint32_t *out)
{
	if (phpdr_past_u32(value)) {
		zend_argument_value_error(arg_num, "must be between 0 and %u", UINT32_MAX);
		return false;
	}
	*out = (uint32_t) value;
	return true;
}

bool phpdr_array_holds(zval *array, uint32_t arg_num, size_t count)
{
	uint32_t held = zend_hash_num_elements(Z_ARRVAL_P(array));

	if (held < count) {
		zend_argument_value_error(arg_num, "must hold at least %zu elements, %u given", count, held);
		return false;
	}
	return true;
}

bool phpdr_u32s_in(zval *array, uint32_t arg_num, size_t count, uint32_t **out)
{
	zval *element;
	size_t i = 0;

	*out = NULL;
	if (array == NULL) {
		return true;
	}
	if (!phpdr_array_holds(array, arg_num, count)) {
		return false;
	}
	*out = safe_emalloc(count, sizeof(**out), sizeof(**out));
	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(array), element) {
		if (i == count) {
			break;
		}
		ZVAL_DEREF(element);
		if (Z_TYPE_P(element) != IS_LONG) {
			zend_argument_type_error(arg_num, "must hold elements of type int, %s given", zend_zval_type_name(element));
		} else if (phpdr_u32(Z_LVAL_P(element), arg_num, &(*out)[i])) {
			i++;
			continue;
		}
		phpdr_free_array(*out);
		*out = NULL;
		return false;
	} ZEND_HASH_FOREACH_END();

	return true;
}

void phpdr_free_array(void *array)
{
	if (array != NULL) {
		efree(array);
	}
}

void phpdr_fields_out(zend_object *obj, const phpdr_field *fields, size_t count, const void *from)
{
	for (size_t i = 0; i < count; i++) {
		const char *at = (const char *) from + fields[i].offset;
		zend_long value;

		if (fields[i].size == 2) {
			uint16_t v;
			memcpy(&v, at, sizeof(v));
			value = (zend_long) v;
		} else {
			uint32_t v;
			memcpy(&v, at, sizeof(v));
			value = (zend_long) v;
		}
		zend_update_property_long(obj->ce, obj, fields[i].name, strlen(fields[i].name), value);
	}
}

bool phpdr_fields_in(zend_object *obj, uint32_t arg_num, const phpdr_field *fields, size_t count, void *to)
{
	for (size_t i = 0; i < count; i++) {
		char *at = (char *) to + fields[i].offset;
		zval rv, *z = zend_read_property(obj->ce, obj, fields[i].name, strlen(fields[i].name), 0, &rv);
		zend_long value;

		if (EG(exception)) {
			return false;
		}
		value = zval_get_long(z);
		if (fields[i].size == 2 ? (value < 0 || value > (zend_long) UINT16_MAX) : phpdr_past_u32(value)) {
			zend_argument_value_error(arg_num, "property $%s does not fit its %zu-byte field", fields[i].name, fields[i].size);
			return false;
		}
		if (fields[i].size == 2) {
			uint16_t v = (uint16_t) value;
			memcpy(at, &v, sizeof(v));
		} else {
			uint32_t v = (uint32_t) value;
			memcpy(at, &v, sizeof(v));
		}
	}
	return true;
}

void phpdr_set(zval *rv, const char *field, zval *value)
{
	zend_update_property(Z_OBJCE_P(rv), Z_OBJ_P(rv), field, strlen(field), value);
	zval_ptr_dtor(value);
}

#ifdef PHPDR_PROBES
bool phpdr_probe_off(const char *id)
{
	const char *off = getenv("PHPDR_PROBE_OFF");

	return off != NULL && strcmp(off, id) == 0;
}
#endif
