#pragma once
// src: RTTI .?AVCChangeLevel@@ (server.dll); schema server.dll.json; public Source SDK game/server/triggers.cpp CChangeLevel.
#include "server_trigger.h"

class CChangeLevel : public CBaseTrigger {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;                    // server.dll:0x976b70 (604 B, slot 7)
    void StartTouch(CBaseEntity* pOther) override;                              // server.dll:0x977c30 (554 B, slot 117)
    void NotifyEntitiesOutOfTransition();                                       // server.dll:0x977550
    bool EntityIsInTransition(CBaseEntity* pEntity);                            // server.dll:0x9771b0
    int InTransitionVolume(CBaseEntity* pEntity, const char* pVolumeName);      // inlined in 0x9771b0
    CBaseEntity* FindLandmark(const char* pLandmarkName);                       // inlined in 0x9771b0

    CUtlString m_sMapName;           // +0x7e0 (DataDesc fieldtype 53 FIELD_UTLSTRING; Spawn calls CUtlString::Set 0xbdc7b0)
    CUtlString m_sLandmarkName;      // +0x7e8
    CEntityIOOutput m_OnChangeLevel; // +0x7f0..+0x818 (src: DataDesc server.dll:0x976740)
    bool m_bTouched;                 // +0x818 (src: DataDesc server.dll:0x976740)
    bool m_bNoTouch;                 // +0x819 (src: DataDesc server.dll:0x976740)
    bool m_bNewChapter;              // +0x81a (src: DataDesc server.dll:0x976740)
};
static_assert(offsetof(CChangeLevel, m_sLandmarkName) == 0x7e8, "CChangeLevel::m_sLandmarkName");
static_assert(offsetof(CChangeLevel, m_bTouched) == 0x818, "CChangeLevel::m_bTouched");
static_assert(offsetof(CChangeLevel, m_bNoTouch) == 0x819, "CChangeLevel::m_bNoTouch");
