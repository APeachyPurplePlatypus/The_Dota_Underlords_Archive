// src: RTTI .?AVCRenderGameSystem@@: the deleting destructor in server.dll:0x4013f0 and client.dll:0x2c1ce0.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_rendergamesystem.h"

CRenderGameSystem::~CRenderGameSystem() = default;
