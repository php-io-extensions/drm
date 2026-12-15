# libdrm support

19 of 65 functions in `xf86drmMode.h` (29.2%), and 9 from `xf86drm.h`.

## `xf86drmMode.h`

| Name | |
| --- | --- |
| `drmModeFreeModeInfo` | not bound |
| `drmModeFreeResources` | bound |
| `drmModeFreeFB` | not bound |
| `drmModeFreeFB2` | not bound |
| `drmModeFreeCrtc` | bound |
| `drmModeFreeConnector` | bound |
| `drmModeFreeEncoder` | bound |
| `drmModeFreePlane` | not bound |
| `drmModeFreePlaneResources` | not bound |
| `drmIsKMS` | bound |
| `drmModeGetResources` | bound |
| `drmModeGetFB` | not bound |
| `drmModeGetFB2` | not bound |
| `drmModeAddFB` | not bound |
| `drmModeAddFB2` | bound |
| `drmModeAddFB2WithModifiers` | not bound |
| `drmModeRmFB` | bound |
| `drmModeCloseFB` | not bound |
| `drmModeDirtyFB` | bound |
| `drmModeGetCrtc` | bound |
| `drmModeSetCrtc` | bound |
| `drmModeSetCursor` | not bound |
| `drmModeSetCursor2` | not bound |
| `drmModeMoveCursor` | not bound |
| `drmModeGetEncoder` | bound |
| `drmModeGetConnector` | bound |
| `drmModeGetConnectorCurrent` | bound |
| `drmModeConnectorGetPossibleCrtcs` | bound |
| `drmModeAttachMode` | not bound |
| `drmModeDetachMode` | not bound |
| `drmModeGetProperty` | not bound |
| `drmModeFreeProperty` | not bound |
| `drmModeGetPropertyBlob` | not bound |
| `drmModeFormatModifierBlobIterNext` | not bound |
| `drmModeFreePropertyBlob` | not bound |
| `drmModeConnectorSetProperty` | not bound |
| `drmCheckModesettingSupported` | not bound |
| `drmModeCrtcSetGamma` | not bound |
| `drmModeCrtcGetGamma` | not bound |
| `drmModePageFlip` | not bound |
| `drmModePageFlipTarget` | not bound |
| `drmModeGetPlaneResources` | not bound |
| `drmModeGetPlane` | not bound |
| `drmModeSetPlane` | not bound |
| `drmModeObjectGetProperties` | not bound |
| `drmModeFreeObjectProperties` | not bound |
| `drmModeObjectSetProperty` | not bound |
| `drmModeAtomicAlloc` | not bound |
| `drmModeAtomicDuplicate` | not bound |
| `drmModeAtomicMerge` | not bound |
| `drmModeAtomicFree` | not bound |
| `drmModeAtomicGetCursor` | not bound |
| `drmModeAtomicSetCursor` | not bound |
| `drmModeAtomicAddProperty` | not bound |
| `drmModeAtomicCommit` | not bound |
| `drmModeCreatePropertyBlob` | not bound |
| `drmModeDestroyPropertyBlob` | not bound |
| `drmModeCreateLease` | not bound |
| `drmModeListLessees` | not bound |
| `drmModeGetLease` | not bound |
| `drmModeRevokeLease` | not bound |
| `drmModeGetConnectorTypeName` | bound |
| `drmModeCreateDumbBuffer` | bound |
| `drmModeDestroyDumbBuffer` | bound |
| `drmModeMapDumbBuffer` | bound |

## Bound from `xf86drm.h`

* `drmGetCap`
* `drmSetClientCap`
* `drmSetMaster`
* `drmDropMaster`
* `drmIsMaster`
* `drmPrimeHandleToFD`
* `drmPrimeFDToHandle`
* `drmCloseBufferHandle`
* `drmGetFormatName`
