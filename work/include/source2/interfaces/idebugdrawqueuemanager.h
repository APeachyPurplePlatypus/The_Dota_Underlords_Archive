#pragma once
// Interface "DebugDrawQueueManager001" (server.dll:0x1118d38), implemented by host.dll's CDebugDrawQueueMgr.
// src: RTTI .?AVCDebugDrawQueueMgr@@; slot 11 is host.dll:0x1e57c0, which appends the callback to a vector.
#include "iapp_system.h"
#include "../tier1/utldelegate.h"

class IDebugDrawQueueMgr : public IAppSystem { // guess: name, from the implementing class
public:
    virtual void AddCallback(const CUtlDelegate<void(void*)>& callback) = 0; // slot 11 (+0x58) guess: name, as in host_game_ops.h
};

extern IDebugDrawQueueMgr* g_pDebugDrawQueueMgr; // src: server.dll:0x1253d68
