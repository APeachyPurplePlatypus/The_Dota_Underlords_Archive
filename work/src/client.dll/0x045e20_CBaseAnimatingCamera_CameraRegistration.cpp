// src: str "camera_baseanimating"; RTTI .?AVCBaseAnimatingCamera@@ (factory client.dll:0x811580 builds the CBaseAnimatingCamera vtable)
//      client.dll:0x045e20 (399 B): dynamic initializer of the camera_baseanimating camera registration -- the name -> type
//      dictionary insert and the type -> factory map insert, each behind its function-local static guard.
//      Camera type 1 is the shipped immediate.
// One registration per translation unit (each camera's own .cpp in the shipped build): with a single
// call site the registration constructor inlines into the initializer as shipped.
// Match depends on the CUtlMemory Init order and the key-copy loop described in
// include/w211_camera_registration.h.

#include "include/w211_camera_registration.h"

class CBaseAnimatingCamera; // src: RTTI .?AVCBaseAnimatingCamera@@

LINK_CAMERA_TO_CLASS(camera_baseanimating, 1, CBaseAnimatingCamera)
