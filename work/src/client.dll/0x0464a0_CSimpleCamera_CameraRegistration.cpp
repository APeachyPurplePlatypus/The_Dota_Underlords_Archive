// src: str "camera_simple"; RTTI .?AVCSimpleCamera@@ (factory client.dll:0x816a20 builds the CSimpleCamera vtable)
//      client.dll:0x0464a0 (391 B): dynamic initializer of the camera_simple camera registration -- the name -> type
//      dictionary insert and the type -> factory map insert, each behind its function-local static guard.
//      Camera type 0 is the shipped immediate.
// One registration per translation unit (each camera's own .cpp in the shipped build): with a single
// call site the registration constructor inlines into the initializer as shipped.
// Match depends on the CUtlMemory Init order and the key-copy loop described in
// include/w211_camera_registration.h.

#include "include/w211_camera_registration.h"

class CSimpleCamera; // src: RTTI .?AVCSimpleCamera@@

LINK_CAMERA_TO_CLASS(camera_simple, 0, CSimpleCamera)
