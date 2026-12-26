// src: RTTI (.?AVCSoundEventEntity@@ in server.dll),
//      schema (work/schemas/server.dll.json: CSoundEventEntity sizeof 0x4f0, base CBaseEntity 0x440),
//      disasm server.dll:0x95ae60..0x95af43 (227 B, 3 CHAININFO chunks; slot 9 Activate override),
//             server.dll:0x95af50..0x95b0b1 (353 B; slot 70 post-spawn source resolve + StartSound).

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entfire_autocomp.h"
#include "source2/server_entities.h"
#include "source2/server_entity_name_search.h"
#include "source2/entity_handle_parts.h"
#include "source2/tier1/utlmap.h"

struct CSoundEventFinishedOutput {
    CEntityOutput m_Base;                                   // +0x00 (40 B)
    CUtlMap<const char*, float, uint16_t> m_mapSavedOpvars; // +0x28 (40 B)
};
static_assert(sizeof(CSoundEventFinishedOutput) == 80, "CSoundEventFinishedOutput size");

class CEntitySystemSoundEventQueue {
public:
    // src: server.dll:0xb1dcc0 (CEntitySystem::AddEvent with variant payload)
    void AddEvent(CEntityInstance* pTarget, const char* pszInput, CEntityInstance* pActivator,
                  CEntityInstance* pCaller, const CEntFireVariant* pValue, float flDelay, int nOutputID);
};
extern CEntitySystemSoundEventQueue* g_pSoundEventEntitySystem; // src: server.dll:0x12538a0

class CSoundEventEntity : public CBaseEntity {
public:
    // src: RTTI CSoundEventEntity slot 9 Activate override (server.dll:0x95ae60, 227 B, 3 chunks)
    void Activate(int nActivateType) override;
    // src: guess - RTTI CSoundEventEntity slot 70 post-spawn initialization (server.dll:0x95af50, 353 B)
    virtual void PostSpawn();
    void RefreshOpvarMap(); // src: server.dll:0x95c0d0

    bool m_bStartOnSpawn;                        // +0x440
    bool m_bToLocalPlayer;                       // +0x441
    bool m_bStopOnNew;                           // +0x442
    bool m_bSaveRestore;                         // +0x443
    bool m_bSavedIsPlaying;                      // +0x444
    float m_flSavedElapsedTime;                  // +0x448
    CUtlSymbolLarge m_iszSoundName;              // +0x450
    CUtlSymbolLarge m_iszSourceEntityName;       // +0x458
    CUtlSymbolLarge m_iszAttachmentName;         // +0x460
    CEntityOutput m_onGUIDChanged;               // +0x468
    CSoundEventFinishedOutput m_onSoundFinished; // +0x490
    uint32_t m_nGUID;                            // +0x4e0
    uint32_t m_nGUIDTail;                        // +0x4e4
    CEntityHandle m_hSource;                     // +0x4e8
    uint32_t m_nSourceTail;                      // +0x4ec
};
static_assert(offsetof(CSoundEventEntity, m_bStartOnSpawn) == 0x440, "CSoundEventEntity::m_bStartOnSpawn");
static_assert(offsetof(CSoundEventEntity, m_bSavedIsPlaying) == 0x444, "CSoundEventEntity::m_bSavedIsPlaying");
static_assert(offsetof(CSoundEventEntity, m_iszSourceEntityName) == 0x458, "CSoundEventEntity::m_iszSourceEntityName");
static_assert(offsetof(CSoundEventEntity, m_hSource) == 0x4e8, "CSoundEventEntity::m_hSource");
static_assert(sizeof(CSoundEventEntity) == 0x4f0, "CSoundEventEntity size");

void CSoundEventEntity::Activate(int nActivateType) {
    if (nActivateType == 2 && m_bSavedIsPlaying) {
        CEntFireVariant emptyParam;
        emptyParam.m_nType = 0;
        emptyParam.m_nFlags = 0;
        emptyParam.m_pData = nullptr;

        CEntFireVariant localParam;
        localParam.m_nType = 0;
        localParam.m_nFlags = 0;
        Server_EntFireCopyVariant(&emptyParam, &localParam);
        g_pSoundEventEntitySystem->AddEvent(this, "StartSound", this, this, &localParam, 1.0f, 0);
    }
    CBaseEntity::Activate(nActivateType);
}

void CSoundEventEntity::PostSpawn() {
    if (m_iszSourceEntityName.m_pString) {
        CBaseEntity* pSource = FindFirstEntityByName(m_iszSourceEntityName.m_pString);
        SetHandlePartsFromEntity(m_hSource, pSource);
    }
    RefreshOpvarMap();
    if (m_bStartOnSpawn) {
        CEntFireVariant emptyParam;
        emptyParam.m_nType = 0;
        emptyParam.m_nFlags = 0;
        emptyParam.m_pData = nullptr;

        CEntFireVariant localParam;
        localParam.m_nType = 0;
        localParam.m_nFlags = 0;
        Server_EntFireCopyVariant(&emptyParam, &localParam);
        g_pSoundEventEntitySystem->AddEvent(this, "StartSound", this, this, &localParam, 0.1f, 0);
    }
}
