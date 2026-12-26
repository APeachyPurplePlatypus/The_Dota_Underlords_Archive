// src: str "camera_noclip"; RTTI .?AVCNoClipCamera@@ (factory client.dll:0x8169c0 builds the CNoClipCamera vtable)
//      client.dll:0x046310 (399 B): dynamic initializer of the camera_noclip camera registration -- the name -> type
//      dictionary insert and the type -> factory map insert, each behind its function-local static guard.
//      Camera type 4 is the shipped immediate.
// One registration per translation unit (each camera's own .cpp in the shipped build): with a single
// call site the registration constructor inlines into the initializer as shipped.
// Match depends on the CUtlMemory Init order and the key-copy loop described in
// include/w211_camera_registration.h.

#include "include/w211_camera_registration.h"

class CNoClipCamera; // src: RTTI .?AVCNoClipCamera@@

LINK_CAMERA_TO_CLASS(camera_noclip, 4, CNoClipCamera)
