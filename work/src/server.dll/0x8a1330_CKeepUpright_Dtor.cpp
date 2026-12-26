// src: RTTI CKeepUpright, primary vtable slot 1 (server.dll:0x8a1330).
// The scalar deleting destructor restores both vtables before base teardown.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_keep_upright.h"

CKeepUpright::~CKeepUpright() = default;
