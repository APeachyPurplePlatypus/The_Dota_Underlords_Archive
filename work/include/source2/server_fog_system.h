#pragma once
// src: RTTI .?AVCFogSystem@@ (vtable slots 0 to 38), size 0x18 (server.dll:0x3d5c70); public Source SDK env_fog_controller.cpp.
#include "source2/server_entities.h"

class CFogController;

class CFogSystem : public CAutoGameSystem {
public:
    void InitMasterController(int nSpawnGroup); // server.dll:0x3cb310 (744 B); called by slot 18 (0x3cb600); guess: the parameter's name

    int m_nUnk10;                                // +0x10 guess: no reader found
    CHandle<CFogController> m_hMasterController; // +0x14
};
static_assert(sizeof(CFogSystem) == 0x18, "CFogSystem size");

extern CFogSystem g_FogSystem; // src: server.dll:0x11f2308
