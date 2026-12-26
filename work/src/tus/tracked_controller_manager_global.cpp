// src: RTTI .?AVCTrackedControllerManager@@ (the static instance at server.dll 0x11fa830 / client.dll carries that vtable)
// Atexit destructor of the static tracked-controller manager: server.dll 0xc45900, client.dll 0xc82160 (36 B).
#include "source2/tracked_controller_manager.h"

static CTrackedControllerManager g_TrackedControllerManager; // guess: name
