#define GAME_DLL
// src: RTTI (.?AVCSoundControllerImp@@ @ server.dll:0x958c40, .?AVCPointValueRemapper@@ @ server.dll:0x90d4f0,
//      .?AVCSosFilterStopSoundEventInfo_t@@ / .?AVCSosStopSoundEventInfo_t@@ / .?AVCSosEventInfo_t@@ /
//      .?AVCSosFilterInfo_t@@ / .?AVCSosCopyRecipientFilter@@ / .?AVCReliableBroadcastRecipientFilter@@ /
//      .?AVCBroadcastRecipientFilter@@ / .?AVCRecipientFilter@@ @ server.dll:0x3f5a40);
//      schema (work/schemas/server.dll.json: CSoundPatch 0x90, CPointValueRemapper 0x640);
//      public Source SDK 2013 game/shared/soundenvelope.cpp CSoundControllerImp::SystemReset.
// Canonical /GL LTCG group: area=game/engine (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).
// Members (all 5 byte-identical in this link):
//   - server.dll:0x3f5a40 (380 B, 4 chunks) StopSoundEvent (unused first param dropped by /GL dead-arg elimination)
//   - server.dll:0x958c40 (147 B, 5 chunks) CSoundControllerImp::SystemReset
//   - server.dll:0x90d4f0 (88 B)            CPointValueRemapper::InputDisable
//   - server.dll:0x90d550 (313 B)           CPointValueRemapper::SetEnabled
//   - server.dll:0x90d400 (239 B, 5 chunks) CPointValueRemapper::InputEnable
// Neighbour, not a member and not matched: server.dll:0x90d0c0 CPointValueRemapper::Activate (shipped 638 B, ours 642 B:
// other registers in the first of two handle lookups). It is the only caller of SetEnabled that varies bForce.
#include <stddef.h>
#include <stdint.h>

#include "source2/server_point_value_remapper.h"
#include "source2/network_entity_handle.h"
#include "source2/networkvar_plain_member.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_entity_think.h"
#include "source2/server_sound_patch.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/server_sound_event_params.h"

// src: guess - StopSoundEvent stops a playing sound event via g_pSoundOpGameSystem and invalidates the handle.
// server.dll:0x3f5a40 (380 B, 4 chunks)
void StopSoundEvent(void* pUnused, SoundEventHandle_t& guid) {
    (void)pUnused;
    CServerSoundOpGameSystem* pSys = g_pSoundOpGameSystem;
    if (guid.m_nGuid) {
        pSys->StopSoundEvent(guid);
        guid.m_nGuid = 0;
        guid.m_nReserved = -1;
    }
}

// server.dll:0x958c40 (147 B, 5 chunks)
void CSoundControllerImp::SystemReset() {
    for (int i = m_soundList.Count() - 1; i >= 0; --i) {
        CSoundPatch* patch = m_soundList[i];
        if (patch->m_isPlaying) {
            SoundEventHandle_t* pGuid = reinterpret_cast<SoundEventHandle_t*>(&patch->m_guid);
            StopSoundEvent(nullptr, *pGuid);
            patch->m_isPlaying = 0;
        }
    }
    m_soundList.Purge();
    m_commandList.m_heap.RemoveAll();
}

NETWORK_VAR_CHANGER_PATH_FIRST(CPointValueRemapper, m_bDisabled)

const float REMAPPER_THINK_INTERVAL = 0.05f; // guess: name

// server.dll:0x90d550 (313 B)
void CPointValueRemapper::SetEnabled(bool bEnabled, bool bForce) {
    if (!bForce && m_bDisabled == !bEnabled)
        return;

    SetNetworkVar<CPointValueRemapper_NetworkVar_m_bDisabled>(m_bDisabled, !bEnabled);

    if (bEnabled) {
        m_bFirstUpdate = true;
        m_flPreviousValue = -1.0f;
        m_flPreviousUpdateTickTime = CurTime();
        Entity_SetNextThink(this, CurTime() + REMAPPER_THINK_INTERVAL, ThinkContextToken());
    } else {
        SoundEventHandle_t& hMovingLoop = reinterpret_cast<SoundEventHandle_t&>(m_sndMovingLoop);
        if (hMovingLoop.m_nGuid) {
            StopSoundEvent(this, hMovingLoop);
            hMovingLoop.m_nGuid = 0;
        }
    }
}

// server.dll:0x90d400 (239 B)
void CPointValueRemapper::InputEnable(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value) {
    SetEnabled(true, false);
}

// server.dll:0x90d4f0 (88 B)
void CPointValueRemapper::InputDisable(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value) {
    SetEnabled(false, false);
}

extern ConVar g_sv_remapper_loopsoundfix; // src: server.dll:0x128a970, str "sv_remapper_loopsoundfix"

NETWORK_HANDLE_CHANGER(CPointValueRemapper, m_hRemapLineStart);
NETWORK_HANDLE_CHANGER(CPointValueRemapper, m_hRemapLineEnd);

typedef CNetworkEntityHandle<CBaseEntity, CPointValueRemapper_NetworkVar_m_hRemapLineStart> RemapLineStartHandle_t;
typedef CNetworkEntityHandle<CBaseEntity, CPointValueRemapper_NetworkVar_m_hRemapLineEnd> RemapLineEndHandle_t;

// server.dll:0x90d0c0 (638 B)
void CPointValueRemapper::Activate(int nActivateType) {
    BaseClass::Activate(nActivateType);

    reinterpret_cast<RemapLineStartHandle_t&>(m_hRemapLineStart) = FindEntityByName(nullptr, m_iszRemapLineStartName, this);
    reinterpret_cast<RemapLineEndHandle_t&>(m_hRemapLineEnd) = FindEntityByName(nullptr, m_iszRemapLineEndName, this);

    AddOutputEntities(m_iszOutputEntityName);
    AddOutputEntities(m_iszOutputEntity2Name);
    AddOutputEntities(m_iszOutputEntity3Name);
    AddOutputEntities(m_iszOutputEntity4Name);

    if (g_sv_remapper_loopsoundfix.GetBool())
        SetEnabled(!m_bDisabled, true);
    else
        SetEnabled(!m_bDisabled, false);
}
