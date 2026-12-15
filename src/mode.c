#include "runtime.h"
#include "../stubs/mode_arginfo.h"

static zend_class_entry *phpdr_ce_drmModeRes;
static zend_class_entry *phpdr_ce_drmModeCrtc;
static zend_class_entry *phpdr_ce_drmModeEncoder;
static zend_class_entry *phpdr_ce_drmModeConnector;
static zend_class_entry *phpdr_ce_drmModeModeInfo;
static zend_class_entry *phpdr_ce_drmModeClip;

static const phpdr_field phpdr_mode_fields[] = {
	PHPDR_FIELD(drmModeModeInfo, clock),
	PHPDR_FIELD(drmModeModeInfo, hdisplay),
	PHPDR_FIELD(drmModeModeInfo, hsync_start),
	PHPDR_FIELD(drmModeModeInfo, hsync_end),
	PHPDR_FIELD(drmModeModeInfo, htotal),
	PHPDR_FIELD(drmModeModeInfo, hskew),
	PHPDR_FIELD(drmModeModeInfo, vdisplay),
	PHPDR_FIELD(drmModeModeInfo, vsync_start),
	PHPDR_FIELD(drmModeModeInfo, vsync_end),
	PHPDR_FIELD(drmModeModeInfo, vtotal),
	PHPDR_FIELD(drmModeModeInfo, vscan),
	PHPDR_FIELD(drmModeModeInfo, vrefresh),
	PHPDR_FIELD(drmModeModeInfo, flags),
	PHPDR_FIELD(drmModeModeInfo, type),
};

static const phpdr_field phpdr_clip_fields[] = {
	PHPDR_FIELD(drmModeClip, x1),
	PHPDR_FIELD(drmModeClip, y1),
	PHPDR_FIELD(drmModeClip, x2),
	PHPDR_FIELD(drmModeClip, y2),
};

static void phpdr_mode_out(zval *rv, const drmModeModeInfo *mode)
{
	object_init_ex(rv, phpdr_ce_drmModeModeInfo);
	phpdr_fields_out(Z_OBJ_P(rv), phpdr_mode_fields, sizeof(phpdr_mode_fields) / sizeof(*phpdr_mode_fields), mode);
	zend_update_property_stringl(Z_OBJCE_P(rv), Z_OBJ_P(rv), "name", sizeof("name") - 1, mode->name, strnlen(mode->name, sizeof(mode->name)));
}

static bool phpdr_mode_in(zval *zv, uint32_t arg_num, drmModeModeInfo *mode)
{
	zval rv, *name;

	memset(mode, 0, sizeof(*mode));
	if (!phpdr_fields_in(Z_OBJ_P(zv), arg_num, phpdr_mode_fields, sizeof(phpdr_mode_fields) / sizeof(*phpdr_mode_fields), mode)) {
		return false;
	}
	name = zend_read_property(Z_OBJCE_P(zv), Z_OBJ_P(zv), "name", sizeof("name") - 1, 0, &rv);
	if (EG(exception)) {
		return false;
	}
	if (Z_STRLEN_P(name) >= sizeof(mode->name)) {
		zend_argument_value_error(arg_num, "property $name must be shorter than %zu bytes", sizeof(mode->name));
		return false;
	}
	memcpy(mode->name, Z_STRVAL_P(name), Z_STRLEN_P(name));
	return true;
}

static void phpdr_fill_drmModeRes(zval *rv, const void *ptr)
{
	const drmModeRes *res = ptr;

	PHPDR_SET_LONG(rv, "count_fbs", res->count_fbs);
	PHPDR_SET_LIST(rv, "fbs", res->fbs, res->count_fbs);
	PHPDR_SET_LONG(rv, "count_crtcs", res->count_crtcs);
	PHPDR_SET_LIST(rv, "crtcs", res->crtcs, res->count_crtcs);
	PHPDR_SET_LONG(rv, "count_connectors", res->count_connectors);
	PHPDR_SET_LIST(rv, "connectors", res->connectors, res->count_connectors);
	PHPDR_SET_LONG(rv, "count_encoders", res->count_encoders);
	PHPDR_SET_LIST(rv, "encoders", res->encoders, res->count_encoders);
	PHPDR_SET_LONG(rv, "min_width", res->min_width);
	PHPDR_SET_LONG(rv, "max_width", res->max_width);
	PHPDR_SET_LONG(rv, "min_height", res->min_height);
	PHPDR_SET_LONG(rv, "max_height", res->max_height);
}

static void phpdr_fill_drmModeCrtc(zval *rv, const void *ptr)
{
	const drmModeCrtc *crtc = ptr;
	zval mode;

	PHPDR_SET_LONG(rv, "crtc_id", crtc->crtc_id);
	PHPDR_SET_LONG(rv, "buffer_id", crtc->buffer_id);
	PHPDR_SET_LONG(rv, "x", crtc->x);
	PHPDR_SET_LONG(rv, "y", crtc->y);
	PHPDR_SET_LONG(rv, "width", crtc->width);
	PHPDR_SET_LONG(rv, "height", crtc->height);
	PHPDR_SET_LONG(rv, "mode_valid", crtc->mode_valid);
	phpdr_mode_out(&mode, &crtc->mode);
	phpdr_set(rv, "mode", &mode);
	PHPDR_SET_LONG(rv, "gamma_size", crtc->gamma_size);
}

static void phpdr_fill_drmModeEncoder(zval *rv, const void *ptr)
{
	const drmModeEncoder *encoder = ptr;

	PHPDR_SET_LONG(rv, "encoder_id", encoder->encoder_id);
	PHPDR_SET_LONG(rv, "encoder_type", encoder->encoder_type);
	PHPDR_SET_LONG(rv, "crtc_id", encoder->crtc_id);
	PHPDR_SET_LONG(rv, "possible_crtcs", encoder->possible_crtcs);
	PHPDR_SET_LONG(rv, "possible_clones", encoder->possible_clones);
}

static void phpdr_fill_drmModeConnector(zval *rv, const void *ptr)
{
	const drmModeConnector *connector = ptr;
	zval modes;

	PHPDR_SET_LONG(rv, "connector_id", connector->connector_id);
	PHPDR_SET_LONG(rv, "encoder_id", connector->encoder_id);
	PHPDR_SET_LONG(rv, "connector_type", connector->connector_type);
	PHPDR_SET_LONG(rv, "connector_type_id", connector->connector_type_id);
	PHPDR_SET_LONG(rv, "connection", connector->connection);
	PHPDR_SET_LONG(rv, "mmWidth", connector->mmWidth);
	PHPDR_SET_LONG(rv, "mmHeight", connector->mmHeight);
	PHPDR_SET_LONG(rv, "subpixel", connector->subpixel);
	PHPDR_SET_LONG(rv, "count_modes", connector->count_modes);
	array_init(&modes);
	for (int i = 0; i < connector->count_modes; i++) {
		zval mode;

		phpdr_mode_out(&mode, &connector->modes[i]);
		add_next_index_zval(&modes, &mode);
	}
	phpdr_set(rv, "modes", &modes);
	PHPDR_SET_LONG(rv, "count_props", connector->count_props);
	PHPDR_SET_LIST(rv, "props", connector->props, connector->count_props);
	PHPDR_SET_LIST(rv, "prop_values", connector->prop_values, connector->count_props);
	PHPDR_SET_LONG(rv, "count_encoders", connector->count_encoders);
	PHPDR_SET_LIST(rv, "encoders", connector->encoders, connector->count_encoders);
}

PHPDR_HANDLE_METHODS(drmModeRes)
PHPDR_HANDLE_METHODS(drmModeCrtc)
PHPDR_HANDLE_METHODS(drmModeEncoder)
PHPDR_HANDLE_METHODS(drmModeConnector)

void phpdr_register_mode(void)
{
	phpdr_ce_drmModeRes = register_class_drmModeRes();
	phpdr_handle_setup(phpdr_ce_drmModeRes);
	phpdr_ce_drmModeCrtc = register_class_drmModeCrtc();
	phpdr_handle_setup(phpdr_ce_drmModeCrtc);
	phpdr_ce_drmModeEncoder = register_class_drmModeEncoder();
	phpdr_handle_setup(phpdr_ce_drmModeEncoder);
	phpdr_ce_drmModeConnector = register_class_drmModeConnector();
	phpdr_handle_setup(phpdr_ce_drmModeConnector);
	phpdr_ce_drmModeModeInfo = register_class_drmModeModeInfo();
	phpdr_ce_drmModeClip = register_class_drmModeClip();
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

ZEND_FUNCTION(drmIsKMS)
{
	zend_long fd_zl;
	int fd;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(fd_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)) {
		RETURN_THROWS();
	}
	RETURN_LONG(drmIsKMS(fd));
}

ZEND_FUNCTION(drmModeGetResources)
{
	zend_long fd_zl;
	int fd;
	drmModeRes *result;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(fd_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)) {
		RETURN_THROWS();
	}
	result = drmModeGetResources(fd);
	PHPDR_FAILED(result == NULL);
	phpdr_box(return_value, result, phpdr_ce_drmModeRes, phpdr_fill_drmModeRes);
}

ZEND_FUNCTION(drmModeFreeResources)
{
	zval *ptr_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(ptr_zv, phpdr_ce_drmModeRes)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in drmModeFreeResources. */
	drmModeFreeResources(phpdr_handle_ptr(ptr_zv));
	phpdr_released(ptr_zv);
}

ZEND_FUNCTION(drmModeGetConnector)
{
	zend_long fd_zl;
	int fd;
	zend_long connectorId_zl;
	uint32_t connectorId;
	drmModeConnector *result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(connectorId_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)
		|| !phpdr_u32(connectorId_zl, 2, &connectorId)) {
		RETURN_THROWS();
	}
	result = drmModeGetConnector(fd, connectorId);
	PHPDR_FAILED(result == NULL);
	phpdr_box(return_value, result, phpdr_ce_drmModeConnector, phpdr_fill_drmModeConnector);
}

ZEND_FUNCTION(drmModeGetConnectorCurrent)
{
	zend_long fd_zl;
	int fd;
	zend_long connector_id_zl;
	uint32_t connector_id;
	drmModeConnector *result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(connector_id_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)
		|| !phpdr_u32(connector_id_zl, 2, &connector_id)) {
		RETURN_THROWS();
	}
	result = drmModeGetConnectorCurrent(fd, connector_id);
	PHPDR_FAILED(result == NULL);
	phpdr_box(return_value, result, phpdr_ce_drmModeConnector, phpdr_fill_drmModeConnector);
}

ZEND_FUNCTION(drmModeFreeConnector)
{
	zval *ptr_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(ptr_zv, phpdr_ce_drmModeConnector)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in drmModeFreeConnector. */
	drmModeFreeConnector(phpdr_handle_ptr(ptr_zv));
	phpdr_released(ptr_zv);
}

ZEND_FUNCTION(drmModeConnectorGetPossibleCrtcs)
{
	zend_long fd_zl;
	int fd;
	zval *connector_zv;
	drmModeConnector *connector;
	uint32_t result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_OBJECT_OF_CLASS(connector_zv, phpdr_ce_drmModeConnector)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)) {
		RETURN_THROWS();
	}
	connector = phpdr_live(connector_zv, 2);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	result = drmModeConnectorGetPossibleCrtcs(fd, connector);
	PHPDR_FAILED(result == 0);
	RETURN_LONG((zend_long) result);
}

ZEND_FUNCTION(drmModeGetConnectorTypeName)
{
	zend_long connector_type_zl;
	uint32_t connector_type;
	const char *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(connector_type_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_u32(connector_type_zl, 1, &connector_type)) {
		RETURN_THROWS();
	}
	name = drmModeGetConnectorTypeName(connector_type);
	if (name == NULL) {
		RETURN_NULL();
	}
	RETURN_STRING(name);
}

ZEND_FUNCTION(drmModeGetEncoder)
{
	zend_long fd_zl;
	int fd;
	zend_long encoder_id_zl;
	uint32_t encoder_id;
	drmModeEncoder *result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(encoder_id_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)
		|| !phpdr_u32(encoder_id_zl, 2, &encoder_id)) {
		RETURN_THROWS();
	}
	result = drmModeGetEncoder(fd, encoder_id);
	PHPDR_FAILED(result == NULL);
	phpdr_box(return_value, result, phpdr_ce_drmModeEncoder, phpdr_fill_drmModeEncoder);
}

ZEND_FUNCTION(drmModeFreeEncoder)
{
	zval *ptr_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(ptr_zv, phpdr_ce_drmModeEncoder)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in drmModeFreeEncoder. */
	drmModeFreeEncoder(phpdr_handle_ptr(ptr_zv));
	phpdr_released(ptr_zv);
}

ZEND_FUNCTION(drmModeGetCrtc)
{
	zend_long fd_zl;
	int fd;
	zend_long crtcId_zl;
	uint32_t crtcId;
	drmModeCrtc *result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(crtcId_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)
		|| !phpdr_u32(crtcId_zl, 2, &crtcId)) {
		RETURN_THROWS();
	}
	result = drmModeGetCrtc(fd, crtcId);
	PHPDR_FAILED(result == NULL);
	phpdr_box(return_value, result, phpdr_ce_drmModeCrtc, phpdr_fill_drmModeCrtc);
}

ZEND_FUNCTION(drmModeFreeCrtc)
{
	zval *ptr_zv;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(ptr_zv, phpdr_ce_drmModeCrtc)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in drmModeFreeCrtc. */
	drmModeFreeCrtc(phpdr_handle_ptr(ptr_zv));
	phpdr_released(ptr_zv);
}

ZEND_FUNCTION(drmModeSetCrtc)
{
	zend_long fd_zl, crtcId_zl, bufferId_zl, x_zl, y_zl, count_zl;
	int fd, count, result;
	uint32_t crtcId, bufferId, x, y, *connectors;
	zval *connectors_zv, *mode_zv;
	drmModeModeInfo mode;

	ZEND_PARSE_PARAMETERS_START(8, 8)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(crtcId_zl)
		Z_PARAM_LONG(bufferId_zl)
		Z_PARAM_LONG(x_zl)
		Z_PARAM_LONG(y_zl)
		Z_PARAM_ARRAY_OR_NULL(connectors_zv)
		Z_PARAM_LONG(count_zl)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(mode_zv, phpdr_ce_drmModeModeInfo)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)
		|| !phpdr_u32(crtcId_zl, 2, &crtcId)
		|| !phpdr_u32(bufferId_zl, 3, &bufferId)
		|| !phpdr_u32(x_zl, 4, &x)
		|| !phpdr_u32(y_zl, 5, &y)
		|| !phpdr_i32(count_zl, 7, &count)
		|| (mode_zv != NULL && !phpdr_mode_in(mode_zv, 8, &mode))
		|| !phpdr_u32s_in(connectors_zv, 6, count > 0 ? (size_t) count : 0, &connectors)) {
		RETURN_THROWS();
	}
	result = drmModeSetCrtc(fd, crtcId, bufferId, x, y, connectors, count, mode_zv != NULL ? &mode : NULL);
	PHPDR_FAILED(result != 0);
	phpdr_free_array(connectors);
	RETURN_LONG(result);
}

ZEND_FUNCTION(drmModeAddFB2)
{
	zend_long fd_zl, width_zl, height_zl, pixel_format_zl, flags_zl;
	int fd, result;
	uint32_t width, height, pixel_format, flags, buf_id = 0;
	uint32_t *bo_handles = NULL, *pitches = NULL, *offsets = NULL;
	zval *bo_handles_zv, *pitches_zv, *offsets_zv, *buf_id_ref;

	ZEND_PARSE_PARAMETERS_START(9, 9)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(width_zl)
		Z_PARAM_LONG(height_zl)
		Z_PARAM_LONG(pixel_format_zl)
		Z_PARAM_ARRAY(bo_handles_zv)
		Z_PARAM_ARRAY(pitches_zv)
		Z_PARAM_ARRAY(offsets_zv)
		Z_PARAM_ZVAL(buf_id_ref)
		Z_PARAM_LONG(flags_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (phpdr_i32(fd_zl, 1, &fd)
		&& phpdr_u32(width_zl, 2, &width)
		&& phpdr_u32(height_zl, 3, &height)
		&& phpdr_u32(pixel_format_zl, 4, &pixel_format)
		&& phpdr_u32(flags_zl, 9, &flags)
		&& phpdr_u32s_in(bo_handles_zv, 5, 4, &bo_handles)
		&& phpdr_u32s_in(pitches_zv, 6, 4, &pitches)
		&& phpdr_u32s_in(offsets_zv, 7, 4, &offsets)) {
		result = drmModeAddFB2(fd, width, height, pixel_format, bo_handles, pitches, offsets, &buf_id, flags);
		PHPDR_FAILED(result != 0);
		if (result == 0) {
			ZEND_TRY_ASSIGN_REF_LONG(buf_id_ref, (zend_long) buf_id);
		}
		RETVAL_LONG(result);
	}
	phpdr_free_array(bo_handles);
	phpdr_free_array(pitches);
	phpdr_free_array(offsets);
}

ZEND_FUNCTION(drmModeRmFB)
{
	zend_long fd_zl;
	int fd;
	zend_long bufferId_zl;
	uint32_t bufferId;
	int result;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(bufferId_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)
		|| !phpdr_u32(bufferId_zl, 2, &bufferId)) {
		RETURN_THROWS();
	}
	result = drmModeRmFB(fd, bufferId);
	PHPDR_FAILED(result != 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(drmModeDirtyFB)
{
	zend_long fd_zl, bufferId_zl, num_clips_zl;
	int fd, result;
	uint32_t bufferId, num_clips;
	zval *clips_zv, *element;
	drmModeClip *clips = NULL;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(bufferId_zl)
		Z_PARAM_ARRAY_OR_NULL(clips_zv)
		Z_PARAM_LONG(num_clips_zl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)
		|| !phpdr_u32(bufferId_zl, 2, &bufferId)
		|| !phpdr_u32(num_clips_zl, 4, &num_clips)
		|| (clips_zv != NULL && !phpdr_array_holds(clips_zv, 3, num_clips))) {
		RETURN_THROWS();
	}
	if (clips_zv != NULL) {
		uint32_t i = 0;

		clips = safe_emalloc(num_clips, sizeof(*clips), sizeof(*clips));
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(clips_zv), element) {
			if (i == num_clips) {
				break;
			}
			ZVAL_DEREF(element);
			if (Z_TYPE_P(element) != IS_OBJECT || Z_OBJCE_P(element) != phpdr_ce_drmModeClip) {
				zend_argument_type_error(3, "must hold elements of type drmModeClip, %s given", zend_zval_type_name(element));
			} else if (phpdr_fields_in(Z_OBJ_P(element), 3, phpdr_clip_fields, sizeof(phpdr_clip_fields) / sizeof(*phpdr_clip_fields), &clips[i])) {
				i++;
				continue;
			}
			phpdr_free_array(clips);
			RETURN_THROWS();
		} ZEND_HASH_FOREACH_END();
	}
	result = drmModeDirtyFB(fd, bufferId, clips, num_clips);
	PHPDR_FAILED(result != 0);
	phpdr_free_array(clips);
	RETURN_LONG(result);
}

ZEND_FUNCTION(drmModeCreateDumbBuffer)
{
	zend_long fd_zl;
	int fd;
	zend_long width_zl;
	uint32_t width;
	zend_long height_zl;
	uint32_t height;
	zend_long bpp_zl;
	uint32_t bpp;
	zend_long flags_zl;
	uint32_t flags;
	zval *handle_ref;
	uint32_t handle = 0;
	zval *pitch_ref;
	uint32_t pitch = 0;
	zval *size_ref;
	uint64_t size = 0;
	int result;

	ZEND_PARSE_PARAMETERS_START(8, 8)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(width_zl)
		Z_PARAM_LONG(height_zl)
		Z_PARAM_LONG(bpp_zl)
		Z_PARAM_LONG(flags_zl)
		Z_PARAM_ZVAL(handle_ref)
		Z_PARAM_ZVAL(pitch_ref)
		Z_PARAM_ZVAL(size_ref)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)
		|| !phpdr_u32(width_zl, 2, &width)
		|| !phpdr_u32(height_zl, 3, &height)
		|| !phpdr_u32(bpp_zl, 4, &bpp)
		|| !phpdr_u32(flags_zl, 5, &flags)) {
		RETURN_THROWS();
	}
	result = drmModeCreateDumbBuffer(fd, width, height, bpp, flags, &handle, &pitch, &size);
	PHPDR_FAILED(result != 0);
	if (result == 0) {
		ZEND_TRY_ASSIGN_REF_LONG(handle_ref, (zend_long) handle);
		ZEND_TRY_ASSIGN_REF_LONG(pitch_ref, (zend_long) pitch);
		ZEND_TRY_ASSIGN_REF_LONG(size_ref, (zend_long) size);
	}
	RETURN_LONG(result);
}

ZEND_FUNCTION(drmModeDestroyDumbBuffer)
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
	result = drmModeDestroyDumbBuffer(fd, handle);
	PHPDR_FAILED(result != 0);
	RETURN_LONG(result);
}

ZEND_FUNCTION(drmModeMapDumbBuffer)
{
	zend_long fd_zl;
	int fd;
	zend_long handle_zl;
	uint32_t handle;
	zval *offset_ref;
	uint64_t offset = 0;
	int result;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(fd_zl)
		Z_PARAM_LONG(handle_zl)
		Z_PARAM_ZVAL(offset_ref)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpdr_i32(fd_zl, 1, &fd)
		|| !phpdr_u32(handle_zl, 2, &handle)) {
		RETURN_THROWS();
	}
	result = drmModeMapDumbBuffer(fd, handle, &offset);
	PHPDR_FAILED(result != 0);
	if (result == 0) {
		ZEND_TRY_ASSIGN_REF_LONG(offset_ref, (zend_long) offset);
	}
	RETURN_LONG(result);
}
