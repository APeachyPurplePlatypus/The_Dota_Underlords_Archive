#pragma once
// src: RTTI .?AVCChangeLevel@@ (server.dll); schema server.dll.json; public Source SDK game/server/triggers.cpp CChangeLevel.
#include "server_trigger.h"

class CChangeLevel : public CBaseTrigger {
public:
    void NotifyEntitiesOutOfTransition();                                       // server.dll:0x977550
    bool EntityIsInTransition(CBaseEntity* pEntity);                            // server.dll:0x9771b0
    int InTransitionVolume(CBaseEntity* pEntity, const char* pVolumeName);      // inlined in 0x9771b0
    CBaseEntity* FindLandmark(const char* pLandmarkName);                       // inlined in 0x9771b0

    CUtlSymbolLarge m_sMapName;      // +0x7e0
    CUtlSymbolLarge m_sLandmarkName; // +0x7e8
};
static_assert(offsetof(CChangeLevel, m_sLandmarkName) == 0x7e8, "CChangeLevel::m_sLandmarkName");
