/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 351b7d9a0791f38e13bf0b9a9056b7b96170be12 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmIsKMS, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_drmModeGetResources, 0, 1, drmModeRes, 1)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeFreeResources, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, ptr, drmModeRes, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_drmModeGetConnector, 0, 2, drmModeConnector, 1)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, connectorId, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_drmModeGetConnectorCurrent, 0, 2, drmModeConnector, 1)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, connector_id, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeFreeConnector, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, ptr, drmModeConnector, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeConnectorGetPossibleCrtcs, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, connector, drmModeConnector, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeGetConnectorTypeName, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, connector_type, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_drmModeGetEncoder, 0, 2, drmModeEncoder, 1)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, encoder_id, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeFreeEncoder, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, ptr, drmModeEncoder, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_drmModeGetCrtc, 0, 2, drmModeCrtc, 1)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, crtcId, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeFreeCrtc, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, ptr, drmModeCrtc, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeSetCrtc, 0, 8, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, crtcId, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bufferId, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, connectors, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, mode, drmModeModeInfo, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeAddFB2, 0, 9, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, pixel_format, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bo_handles, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, pitches, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, offsets, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(1, buf_id, IS_LONG, 1)
	ZEND_ARG_TYPE_INFO(0, flags, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeRmFB, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bufferId, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeDirtyFB, 0, 4, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bufferId, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, clips, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, num_clips, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeCreateDumbBuffer, 0, 8, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bpp, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, flags, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, handle, IS_LONG, 1)
	ZEND_ARG_TYPE_INFO(1, pitch, IS_LONG, 1)
	ZEND_ARG_TYPE_INFO(1, size, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeDestroyDumbBuffer, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, handle, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_drmModeMapDumbBuffer, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, handle, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, offset, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_drmModeRes___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_drmModeRes_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_drmModeRes_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_drmModeCrtc___construct arginfo_class_drmModeRes___construct

#define arginfo_class_drmModeCrtc_pointer arginfo_class_drmModeRes_pointer

#define arginfo_class_drmModeCrtc_fromPointer arginfo_class_drmModeRes_fromPointer

#define arginfo_class_drmModeEncoder___construct arginfo_class_drmModeRes___construct

#define arginfo_class_drmModeEncoder_pointer arginfo_class_drmModeRes_pointer

#define arginfo_class_drmModeEncoder_fromPointer arginfo_class_drmModeRes_fromPointer

#define arginfo_class_drmModeConnector___construct arginfo_class_drmModeRes___construct

#define arginfo_class_drmModeConnector_pointer arginfo_class_drmModeRes_pointer

#define arginfo_class_drmModeConnector_fromPointer arginfo_class_drmModeRes_fromPointer

ZEND_FUNCTION(drmIsKMS);
ZEND_FUNCTION(drmModeGetResources);
ZEND_FUNCTION(drmModeFreeResources);
ZEND_FUNCTION(drmModeGetConnector);
ZEND_FUNCTION(drmModeGetConnectorCurrent);
ZEND_FUNCTION(drmModeFreeConnector);
ZEND_FUNCTION(drmModeConnectorGetPossibleCrtcs);
ZEND_FUNCTION(drmModeGetConnectorTypeName);
ZEND_FUNCTION(drmModeGetEncoder);
ZEND_FUNCTION(drmModeFreeEncoder);
ZEND_FUNCTION(drmModeGetCrtc);
ZEND_FUNCTION(drmModeFreeCrtc);
ZEND_FUNCTION(drmModeSetCrtc);
ZEND_FUNCTION(drmModeAddFB2);
ZEND_FUNCTION(drmModeRmFB);
ZEND_FUNCTION(drmModeDirtyFB);
ZEND_FUNCTION(drmModeCreateDumbBuffer);
ZEND_FUNCTION(drmModeDestroyDumbBuffer);
ZEND_FUNCTION(drmModeMapDumbBuffer);
ZEND_METHOD(drmModeRes, __construct);
ZEND_METHOD(drmModeRes, pointer);
ZEND_METHOD(drmModeRes, fromPointer);
ZEND_METHOD(drmModeCrtc, __construct);
ZEND_METHOD(drmModeCrtc, pointer);
ZEND_METHOD(drmModeCrtc, fromPointer);
ZEND_METHOD(drmModeEncoder, __construct);
ZEND_METHOD(drmModeEncoder, pointer);
ZEND_METHOD(drmModeEncoder, fromPointer);
ZEND_METHOD(drmModeConnector, __construct);
ZEND_METHOD(drmModeConnector, pointer);
ZEND_METHOD(drmModeConnector, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(drmIsKMS, arginfo_drmIsKMS)
	ZEND_FE(drmModeGetResources, arginfo_drmModeGetResources)
	ZEND_FE(drmModeFreeResources, arginfo_drmModeFreeResources)
	ZEND_FE(drmModeGetConnector, arginfo_drmModeGetConnector)
	ZEND_FE(drmModeGetConnectorCurrent, arginfo_drmModeGetConnectorCurrent)
	ZEND_FE(drmModeFreeConnector, arginfo_drmModeFreeConnector)
	ZEND_FE(drmModeConnectorGetPossibleCrtcs, arginfo_drmModeConnectorGetPossibleCrtcs)
	ZEND_FE(drmModeGetConnectorTypeName, arginfo_drmModeGetConnectorTypeName)
	ZEND_FE(drmModeGetEncoder, arginfo_drmModeGetEncoder)
	ZEND_FE(drmModeFreeEncoder, arginfo_drmModeFreeEncoder)
	ZEND_FE(drmModeGetCrtc, arginfo_drmModeGetCrtc)
	ZEND_FE(drmModeFreeCrtc, arginfo_drmModeFreeCrtc)
	ZEND_FE(drmModeSetCrtc, arginfo_drmModeSetCrtc)
	ZEND_FE(drmModeAddFB2, arginfo_drmModeAddFB2)
	ZEND_FE(drmModeRmFB, arginfo_drmModeRmFB)
	ZEND_FE(drmModeDirtyFB, arginfo_drmModeDirtyFB)
	ZEND_FE(drmModeCreateDumbBuffer, arginfo_drmModeCreateDumbBuffer)
	ZEND_FE(drmModeDestroyDumbBuffer, arginfo_drmModeDestroyDumbBuffer)
	ZEND_FE(drmModeMapDumbBuffer, arginfo_drmModeMapDumbBuffer)
	ZEND_FE_END
};

static const zend_function_entry class_drmModeRes_methods[] = {
	ZEND_ME(drmModeRes, __construct, arginfo_class_drmModeRes___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(drmModeRes, pointer, arginfo_class_drmModeRes_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(drmModeRes, fromPointer, arginfo_class_drmModeRes_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_drmModeCrtc_methods[] = {
	ZEND_ME(drmModeCrtc, __construct, arginfo_class_drmModeCrtc___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(drmModeCrtc, pointer, arginfo_class_drmModeCrtc_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(drmModeCrtc, fromPointer, arginfo_class_drmModeCrtc_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_drmModeEncoder_methods[] = {
	ZEND_ME(drmModeEncoder, __construct, arginfo_class_drmModeEncoder___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(drmModeEncoder, pointer, arginfo_class_drmModeEncoder_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(drmModeEncoder, fromPointer, arginfo_class_drmModeEncoder_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_drmModeConnector_methods[] = {
	ZEND_ME(drmModeConnector, __construct, arginfo_class_drmModeConnector___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(drmModeConnector, pointer, arginfo_class_drmModeConnector_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(drmModeConnector, fromPointer, arginfo_class_drmModeConnector_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_drmModeRes(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "drmModeRes", class_drmModeRes_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	zval property_count_fbs_default_value;
	ZVAL_UNDEF(&property_count_fbs_default_value);
	zend_string *property_count_fbs_name = zend_string_init("count_fbs", sizeof("count_fbs") - 1, 1);
	zend_declare_typed_property(class_entry, property_count_fbs_name, &property_count_fbs_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_count_fbs_name);

	zval property_fbs_default_value;
	ZVAL_UNDEF(&property_fbs_default_value);
	zend_string *property_fbs_name = zend_string_init("fbs", sizeof("fbs") - 1, 1);
	zend_declare_typed_property(class_entry, property_fbs_name, &property_fbs_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_fbs_name);

	zval property_count_crtcs_default_value;
	ZVAL_UNDEF(&property_count_crtcs_default_value);
	zend_string *property_count_crtcs_name = zend_string_init("count_crtcs", sizeof("count_crtcs") - 1, 1);
	zend_declare_typed_property(class_entry, property_count_crtcs_name, &property_count_crtcs_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_count_crtcs_name);

	zval property_crtcs_default_value;
	ZVAL_UNDEF(&property_crtcs_default_value);
	zend_string *property_crtcs_name = zend_string_init("crtcs", sizeof("crtcs") - 1, 1);
	zend_declare_typed_property(class_entry, property_crtcs_name, &property_crtcs_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_crtcs_name);

	zval property_count_connectors_default_value;
	ZVAL_UNDEF(&property_count_connectors_default_value);
	zend_string *property_count_connectors_name = zend_string_init("count_connectors", sizeof("count_connectors") - 1, 1);
	zend_declare_typed_property(class_entry, property_count_connectors_name, &property_count_connectors_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_count_connectors_name);

	zval property_connectors_default_value;
	ZVAL_UNDEF(&property_connectors_default_value);
	zend_string *property_connectors_name = zend_string_init("connectors", sizeof("connectors") - 1, 1);
	zend_declare_typed_property(class_entry, property_connectors_name, &property_connectors_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_connectors_name);

	zval property_count_encoders_default_value;
	ZVAL_UNDEF(&property_count_encoders_default_value);
	zend_string *property_count_encoders_name = zend_string_init("count_encoders", sizeof("count_encoders") - 1, 1);
	zend_declare_typed_property(class_entry, property_count_encoders_name, &property_count_encoders_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_count_encoders_name);

	zval property_encoders_default_value;
	ZVAL_UNDEF(&property_encoders_default_value);
	zend_string *property_encoders_name = zend_string_init("encoders", sizeof("encoders") - 1, 1);
	zend_declare_typed_property(class_entry, property_encoders_name, &property_encoders_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_encoders_name);

	zval property_min_width_default_value;
	ZVAL_UNDEF(&property_min_width_default_value);
	zend_string *property_min_width_name = zend_string_init("min_width", sizeof("min_width") - 1, 1);
	zend_declare_typed_property(class_entry, property_min_width_name, &property_min_width_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_min_width_name);

	zval property_max_width_default_value;
	ZVAL_UNDEF(&property_max_width_default_value);
	zend_string *property_max_width_name = zend_string_init("max_width", sizeof("max_width") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_width_name, &property_max_width_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_width_name);

	zval property_min_height_default_value;
	ZVAL_UNDEF(&property_min_height_default_value);
	zend_string *property_min_height_name = zend_string_init("min_height", sizeof("min_height") - 1, 1);
	zend_declare_typed_property(class_entry, property_min_height_name, &property_min_height_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_min_height_name);

	zval property_max_height_default_value;
	ZVAL_UNDEF(&property_max_height_default_value);
	zend_string *property_max_height_name = zend_string_init("max_height", sizeof("max_height") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_height_name, &property_max_height_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_height_name);

	return class_entry;
}

static zend_class_entry *register_class_drmModeModeInfo(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "drmModeModeInfo", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);

	zval property_clock_default_value;
	ZVAL_LONG(&property_clock_default_value, 0);
	zend_string *property_clock_name = zend_string_init("clock", sizeof("clock") - 1, 1);
	zend_declare_typed_property(class_entry, property_clock_name, &property_clock_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_clock_name);

	zval property_hdisplay_default_value;
	ZVAL_LONG(&property_hdisplay_default_value, 0);
	zend_string *property_hdisplay_name = zend_string_init("hdisplay", sizeof("hdisplay") - 1, 1);
	zend_declare_typed_property(class_entry, property_hdisplay_name, &property_hdisplay_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_hdisplay_name);

	zval property_hsync_start_default_value;
	ZVAL_LONG(&property_hsync_start_default_value, 0);
	zend_string *property_hsync_start_name = zend_string_init("hsync_start", sizeof("hsync_start") - 1, 1);
	zend_declare_typed_property(class_entry, property_hsync_start_name, &property_hsync_start_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_hsync_start_name);

	zval property_hsync_end_default_value;
	ZVAL_LONG(&property_hsync_end_default_value, 0);
	zend_string *property_hsync_end_name = zend_string_init("hsync_end", sizeof("hsync_end") - 1, 1);
	zend_declare_typed_property(class_entry, property_hsync_end_name, &property_hsync_end_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_hsync_end_name);

	zval property_htotal_default_value;
	ZVAL_LONG(&property_htotal_default_value, 0);
	zend_string *property_htotal_name = zend_string_init("htotal", sizeof("htotal") - 1, 1);
	zend_declare_typed_property(class_entry, property_htotal_name, &property_htotal_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_htotal_name);

	zval property_hskew_default_value;
	ZVAL_LONG(&property_hskew_default_value, 0);
	zend_string *property_hskew_name = zend_string_init("hskew", sizeof("hskew") - 1, 1);
	zend_declare_typed_property(class_entry, property_hskew_name, &property_hskew_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_hskew_name);

	zval property_vdisplay_default_value;
	ZVAL_LONG(&property_vdisplay_default_value, 0);
	zend_string *property_vdisplay_name = zend_string_init("vdisplay", sizeof("vdisplay") - 1, 1);
	zend_declare_typed_property(class_entry, property_vdisplay_name, &property_vdisplay_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_vdisplay_name);

	zval property_vsync_start_default_value;
	ZVAL_LONG(&property_vsync_start_default_value, 0);
	zend_string *property_vsync_start_name = zend_string_init("vsync_start", sizeof("vsync_start") - 1, 1);
	zend_declare_typed_property(class_entry, property_vsync_start_name, &property_vsync_start_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_vsync_start_name);

	zval property_vsync_end_default_value;
	ZVAL_LONG(&property_vsync_end_default_value, 0);
	zend_string *property_vsync_end_name = zend_string_init("vsync_end", sizeof("vsync_end") - 1, 1);
	zend_declare_typed_property(class_entry, property_vsync_end_name, &property_vsync_end_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_vsync_end_name);

	zval property_vtotal_default_value;
	ZVAL_LONG(&property_vtotal_default_value, 0);
	zend_string *property_vtotal_name = zend_string_init("vtotal", sizeof("vtotal") - 1, 1);
	zend_declare_typed_property(class_entry, property_vtotal_name, &property_vtotal_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_vtotal_name);

	zval property_vscan_default_value;
	ZVAL_LONG(&property_vscan_default_value, 0);
	zend_string *property_vscan_name = zend_string_init("vscan", sizeof("vscan") - 1, 1);
	zend_declare_typed_property(class_entry, property_vscan_name, &property_vscan_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_vscan_name);

	zval property_vrefresh_default_value;
	ZVAL_LONG(&property_vrefresh_default_value, 0);
	zend_string *property_vrefresh_name = zend_string_init("vrefresh", sizeof("vrefresh") - 1, 1);
	zend_declare_typed_property(class_entry, property_vrefresh_name, &property_vrefresh_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_vrefresh_name);

	zval property_flags_default_value;
	ZVAL_LONG(&property_flags_default_value, 0);
	zend_string *property_flags_name = zend_string_init("flags", sizeof("flags") - 1, 1);
	zend_declare_typed_property(class_entry, property_flags_name, &property_flags_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_flags_name);

	zval property_type_default_value;
	ZVAL_LONG(&property_type_default_value, 0);
	zend_string *property_type_name = zend_string_init("type", sizeof("type") - 1, 1);
	zend_declare_typed_property(class_entry, property_type_name, &property_type_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_type_name);

	zval property_name_default_value;
	ZVAL_EMPTY_STRING(&property_name_default_value);
	zend_string *property_name_name = zend_string_init("name", sizeof("name") - 1, 1);
	zend_declare_typed_property(class_entry, property_name_name, &property_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release(property_name_name);

	return class_entry;
}

static zend_class_entry *register_class_drmModeClip(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "drmModeClip", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);

	zval property_x1_default_value;
	ZVAL_LONG(&property_x1_default_value, 0);
	zend_string *property_x1_name = zend_string_init("x1", sizeof("x1") - 1, 1);
	zend_declare_typed_property(class_entry, property_x1_name, &property_x1_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_x1_name);

	zval property_y1_default_value;
	ZVAL_LONG(&property_y1_default_value, 0);
	zend_string *property_y1_name = zend_string_init("y1", sizeof("y1") - 1, 1);
	zend_declare_typed_property(class_entry, property_y1_name, &property_y1_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_y1_name);

	zval property_x2_default_value;
	ZVAL_LONG(&property_x2_default_value, 0);
	zend_string *property_x2_name = zend_string_init("x2", sizeof("x2") - 1, 1);
	zend_declare_typed_property(class_entry, property_x2_name, &property_x2_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_x2_name);

	zval property_y2_default_value;
	ZVAL_LONG(&property_y2_default_value, 0);
	zend_string *property_y2_name = zend_string_init("y2", sizeof("y2") - 1, 1);
	zend_declare_typed_property(class_entry, property_y2_name, &property_y2_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_y2_name);

	return class_entry;
}

static zend_class_entry *register_class_drmModeCrtc(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "drmModeCrtc", class_drmModeCrtc_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	zval property_crtc_id_default_value;
	ZVAL_UNDEF(&property_crtc_id_default_value);
	zend_string *property_crtc_id_name = zend_string_init("crtc_id", sizeof("crtc_id") - 1, 1);
	zend_declare_typed_property(class_entry, property_crtc_id_name, &property_crtc_id_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_crtc_id_name);

	zval property_buffer_id_default_value;
	ZVAL_UNDEF(&property_buffer_id_default_value);
	zend_string *property_buffer_id_name = zend_string_init("buffer_id", sizeof("buffer_id") - 1, 1);
	zend_declare_typed_property(class_entry, property_buffer_id_name, &property_buffer_id_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_buffer_id_name);

	zval property_x_default_value;
	ZVAL_UNDEF(&property_x_default_value);
	zend_string *property_x_name = zend_string_init("x", sizeof("x") - 1, 1);
	zend_declare_typed_property(class_entry, property_x_name, &property_x_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_x_name);

	zval property_y_default_value;
	ZVAL_UNDEF(&property_y_default_value);
	zend_string *property_y_name = zend_string_init("y", sizeof("y") - 1, 1);
	zend_declare_typed_property(class_entry, property_y_name, &property_y_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_y_name);

	zval property_width_default_value;
	ZVAL_UNDEF(&property_width_default_value);
	zend_string *property_width_name = zend_string_init("width", sizeof("width") - 1, 1);
	zend_declare_typed_property(class_entry, property_width_name, &property_width_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_width_name);

	zval property_height_default_value;
	ZVAL_UNDEF(&property_height_default_value);
	zend_string *property_height_name = zend_string_init("height", sizeof("height") - 1, 1);
	zend_declare_typed_property(class_entry, property_height_name, &property_height_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_height_name);

	zval property_mode_valid_default_value;
	ZVAL_UNDEF(&property_mode_valid_default_value);
	zend_string *property_mode_valid_name = zend_string_init("mode_valid", sizeof("mode_valid") - 1, 1);
	zend_declare_typed_property(class_entry, property_mode_valid_name, &property_mode_valid_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_mode_valid_name);

	zval property_mode_default_value;
	ZVAL_UNDEF(&property_mode_default_value);
	zend_string *property_mode_name = zend_string_init("mode", sizeof("mode") - 1, 1);
	zend_string *property_mode_class_drmModeModeInfo = zend_string_init("drmModeModeInfo", sizeof("drmModeModeInfo")-1, 1);
	zend_declare_typed_property(class_entry, property_mode_name, &property_mode_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_mode_class_drmModeModeInfo, 0, 0));
	zend_string_release(property_mode_name);

	zval property_gamma_size_default_value;
	ZVAL_UNDEF(&property_gamma_size_default_value);
	zend_string *property_gamma_size_name = zend_string_init("gamma_size", sizeof("gamma_size") - 1, 1);
	zend_declare_typed_property(class_entry, property_gamma_size_name, &property_gamma_size_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_gamma_size_name);

	return class_entry;
}

static zend_class_entry *register_class_drmModeEncoder(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "drmModeEncoder", class_drmModeEncoder_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	zval property_encoder_id_default_value;
	ZVAL_UNDEF(&property_encoder_id_default_value);
	zend_string *property_encoder_id_name = zend_string_init("encoder_id", sizeof("encoder_id") - 1, 1);
	zend_declare_typed_property(class_entry, property_encoder_id_name, &property_encoder_id_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_encoder_id_name);

	zval property_encoder_type_default_value;
	ZVAL_UNDEF(&property_encoder_type_default_value);
	zend_string *property_encoder_type_name = zend_string_init("encoder_type", sizeof("encoder_type") - 1, 1);
	zend_declare_typed_property(class_entry, property_encoder_type_name, &property_encoder_type_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_encoder_type_name);

	zval property_crtc_id_default_value;
	ZVAL_UNDEF(&property_crtc_id_default_value);
	zend_string *property_crtc_id_name = zend_string_init("crtc_id", sizeof("crtc_id") - 1, 1);
	zend_declare_typed_property(class_entry, property_crtc_id_name, &property_crtc_id_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_crtc_id_name);

	zval property_possible_crtcs_default_value;
	ZVAL_UNDEF(&property_possible_crtcs_default_value);
	zend_string *property_possible_crtcs_name = zend_string_init("possible_crtcs", sizeof("possible_crtcs") - 1, 1);
	zend_declare_typed_property(class_entry, property_possible_crtcs_name, &property_possible_crtcs_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_possible_crtcs_name);

	zval property_possible_clones_default_value;
	ZVAL_UNDEF(&property_possible_clones_default_value);
	zend_string *property_possible_clones_name = zend_string_init("possible_clones", sizeof("possible_clones") - 1, 1);
	zend_declare_typed_property(class_entry, property_possible_clones_name, &property_possible_clones_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_possible_clones_name);

	return class_entry;
}

static zend_class_entry *register_class_drmModeConnector(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "drmModeConnector", class_drmModeConnector_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	zval property_connector_id_default_value;
	ZVAL_UNDEF(&property_connector_id_default_value);
	zend_string *property_connector_id_name = zend_string_init("connector_id", sizeof("connector_id") - 1, 1);
	zend_declare_typed_property(class_entry, property_connector_id_name, &property_connector_id_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_connector_id_name);

	zval property_encoder_id_default_value;
	ZVAL_UNDEF(&property_encoder_id_default_value);
	zend_string *property_encoder_id_name = zend_string_init("encoder_id", sizeof("encoder_id") - 1, 1);
	zend_declare_typed_property(class_entry, property_encoder_id_name, &property_encoder_id_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_encoder_id_name);

	zval property_connector_type_default_value;
	ZVAL_UNDEF(&property_connector_type_default_value);
	zend_string *property_connector_type_name = zend_string_init("connector_type", sizeof("connector_type") - 1, 1);
	zend_declare_typed_property(class_entry, property_connector_type_name, &property_connector_type_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_connector_type_name);

	zval property_connector_type_id_default_value;
	ZVAL_UNDEF(&property_connector_type_id_default_value);
	zend_string *property_connector_type_id_name = zend_string_init("connector_type_id", sizeof("connector_type_id") - 1, 1);
	zend_declare_typed_property(class_entry, property_connector_type_id_name, &property_connector_type_id_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_connector_type_id_name);

	zval property_connection_default_value;
	ZVAL_UNDEF(&property_connection_default_value);
	zend_string *property_connection_name = zend_string_init("connection", sizeof("connection") - 1, 1);
	zend_declare_typed_property(class_entry, property_connection_name, &property_connection_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_connection_name);

	zval property_mmWidth_default_value;
	ZVAL_UNDEF(&property_mmWidth_default_value);
	zend_string *property_mmWidth_name = zend_string_init("mmWidth", sizeof("mmWidth") - 1, 1);
	zend_declare_typed_property(class_entry, property_mmWidth_name, &property_mmWidth_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_mmWidth_name);

	zval property_mmHeight_default_value;
	ZVAL_UNDEF(&property_mmHeight_default_value);
	zend_string *property_mmHeight_name = zend_string_init("mmHeight", sizeof("mmHeight") - 1, 1);
	zend_declare_typed_property(class_entry, property_mmHeight_name, &property_mmHeight_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_mmHeight_name);

	zval property_subpixel_default_value;
	ZVAL_UNDEF(&property_subpixel_default_value);
	zend_string *property_subpixel_name = zend_string_init("subpixel", sizeof("subpixel") - 1, 1);
	zend_declare_typed_property(class_entry, property_subpixel_name, &property_subpixel_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_subpixel_name);

	zval property_count_modes_default_value;
	ZVAL_UNDEF(&property_count_modes_default_value);
	zend_string *property_count_modes_name = zend_string_init("count_modes", sizeof("count_modes") - 1, 1);
	zend_declare_typed_property(class_entry, property_count_modes_name, &property_count_modes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_count_modes_name);

	zval property_modes_default_value;
	ZVAL_UNDEF(&property_modes_default_value);
	zend_string *property_modes_name = zend_string_init("modes", sizeof("modes") - 1, 1);
	zend_declare_typed_property(class_entry, property_modes_name, &property_modes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_modes_name);

	zval property_count_props_default_value;
	ZVAL_UNDEF(&property_count_props_default_value);
	zend_string *property_count_props_name = zend_string_init("count_props", sizeof("count_props") - 1, 1);
	zend_declare_typed_property(class_entry, property_count_props_name, &property_count_props_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_count_props_name);

	zval property_props_default_value;
	ZVAL_UNDEF(&property_props_default_value);
	zend_string *property_props_name = zend_string_init("props", sizeof("props") - 1, 1);
	zend_declare_typed_property(class_entry, property_props_name, &property_props_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_props_name);

	zval property_prop_values_default_value;
	ZVAL_UNDEF(&property_prop_values_default_value);
	zend_string *property_prop_values_name = zend_string_init("prop_values", sizeof("prop_values") - 1, 1);
	zend_declare_typed_property(class_entry, property_prop_values_name, &property_prop_values_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_prop_values_name);

	zval property_count_encoders_default_value;
	ZVAL_UNDEF(&property_count_encoders_default_value);
	zend_string *property_count_encoders_name = zend_string_init("count_encoders", sizeof("count_encoders") - 1, 1);
	zend_declare_typed_property(class_entry, property_count_encoders_name, &property_count_encoders_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_count_encoders_name);

	zval property_encoders_default_value;
	ZVAL_UNDEF(&property_encoders_default_value);
	zend_string *property_encoders_name = zend_string_init("encoders", sizeof("encoders") - 1, 1);
	zend_declare_typed_property(class_entry, property_encoders_name, &property_encoders_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_encoders_name);

	return class_entry;
}
