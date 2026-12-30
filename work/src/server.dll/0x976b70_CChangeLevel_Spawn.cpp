// src: RTTI (.?AVCChangeLevel@@ in server.dll, vtable slot 7 Spawn);
//      str ("a trigger_changelevel doesn't have a map", "trigger_changelevel to %s doesn't have a landmark");
//      imp:tier0.dll!Msg; public Source SDK game/server/triggers.cpp CChangeLevel::Spawn.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#include "source2/server_change_level.h"
#include "source2/server_entity_key_values.h"
#include "include/entity_flag_setters.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

void Server_BaseTriggerInitTrigger(CBaseTrigger* pSelf, const CEntityKeyValues* pKV); // src: server.dll:0x96f7c0

static const uint32_t KEY_MAP = 0x730ffe24u;      // MurmurHash2Lower("map")
static const uint32_t KEY_LANDMARK = 0xcc88a93bu; // MurmurHash2Lower("landmark")
static const int16_t FIELD_TYPE_CSTRING = 0x1e;   // FIELD_CSTRING (30)

// src: public Source SDK triggers.h / triggers.cpp
enum {
    SF_TRIGGER_ALLOW_CLIENTS = 0x1,
    SF_CHANGELEVEL_NOTOUCH = 0x2,
    SF_CHANGELEVEL_CHAPTER = 0x4,
};

inline void ClearSpawnFlags(CBaseEntity* pEntity) {
    SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(pEntity->m_spawnflags, 0u);
}

// server.dll:0x976b70 (604 B)
void CChangeLevel::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseTrigger::Spawn(pKeyValues);

    CEntityKeyValues* pKV = const_cast<CEntityKeyValues*>(pKeyValues);
    if (pKeyValues->HasKey(KEY_MAP)) {
        const CEntityKeyValues::KeyValueInfo_t& kv = GetEntityKeyValue(pKV, KEY_MAP);
        const char* pszMap = (kv.m_nType == FIELD_TYPE_CSTRING) ? static_cast<const char*>(kv.m_pValue) : "";
        m_sMapName = pszMap;
    }

    if (pKeyValues->HasKey(KEY_LANDMARK)) {
        const CEntityKeyValues::KeyValueInfo_t& kv = GetEntityKeyValue(pKV, KEY_LANDMARK);
        const char* pszLandmark = (kv.m_nType == FIELD_TYPE_CSTRING) ? static_cast<const char*>(kv.m_pValue) : nullptr;
        m_sLandmarkName = pszLandmark;
    }

    if (m_sMapName.IsEmpty()) {
        Msg("a trigger_changelevel doesn't have a map");
    }

    if (m_sLandmarkName.IsEmpty()) {
        Msg("trigger_changelevel to %s doesn't have a landmark", m_sMapName.Get());
    }

    m_bNoTouch = HasSpawnFlags(this, SF_CHANGELEVEL_NOTOUCH);
    m_bNewChapter = HasSpawnFlags(this, SF_CHANGELEVEL_CHAPTER);
    ClearSpawnFlags(this);
    if (!m_bNoTouch) {
        AddSpawnFlags(this, SF_TRIGGER_ALLOW_CLIENTS);
    }

    Server_BaseTriggerInitTrigger(this, pKeyValues);
}
