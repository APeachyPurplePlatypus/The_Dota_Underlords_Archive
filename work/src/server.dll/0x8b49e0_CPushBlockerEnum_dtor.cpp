// src: RTTI .?AVCPushBlockerEnum@@ (vtable server.dll:0xf480a8 slot 0); public Source SDK 2013 game/server/pushentity.cpp
//      CPushBlockerEnum (trace filter used while a pusher moves). The destructor is the implicit one: it releases the
//      entity list of the filter member.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_push_blocker_enum.h"

// server.dll:0x8b49e0 (173 B), scalar deleting destructor; the constructor is defined here to emit the vtable.
CPushBlockerEnum::CPushBlockerEnum() = default;
