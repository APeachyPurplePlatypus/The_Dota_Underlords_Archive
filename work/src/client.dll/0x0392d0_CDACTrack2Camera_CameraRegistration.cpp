// src: str "camera_track2"; RTTI .?AVCDACTrack2Camera@@ (factory client.dll:0x6cd9a0 builds the CDACTrack2Camera vtable)
//      client.dll:0x0392d0 (399 B): dynamic initializer of the camera_track2 camera registration -- the name -> type
//      dictionary insert and the type -> factory map insert, each behind its function-local static guard.
//      Camera type 5001 is the shipped immediate.
// One registration per translation unit (each camera's own .cpp in the shipped build): with a single
// call site the registration constructor inlines into the initializer as shipped.
// Match depends on the CUtlMemory Init order and the key-copy loop described in
// include/w211_camera_registration.h.

#include "include/w211_camera_registration.h"

class CDACTrack2Camera; // src: RTTI .?AVCDACTrack2Camera@@

LINK_CAMERA_TO_CLASS(camera_track2, 5001, CDACTrack2Camera)
