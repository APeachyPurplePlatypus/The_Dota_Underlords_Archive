// src: str "camera_free"; RTTI .?AVCFreeCamera@@ (factory client.dll:0x8118c0 builds the CFreeCamera vtable)
//      client.dll:0x045fb0 (399 B): dynamic initializer of the camera_free camera registration -- the name -> type
//      dictionary insert and the type -> factory map insert, each behind its function-local static guard.
//      Camera type 2 is the shipped immediate.
// One registration per translation unit (each camera's own .cpp in the shipped build): with a single
// call site the registration constructor inlines into the initializer as shipped.
// Match depends on the CUtlMemory Init order and the key-copy loop described in
// include/w211_camera_registration.h.

#include "include/w211_camera_registration.h"

class CFreeCamera; // src: RTTI .?AVCFreeCamera@@

LINK_CAMERA_TO_CLASS(camera_free, 2, CFreeCamera)
