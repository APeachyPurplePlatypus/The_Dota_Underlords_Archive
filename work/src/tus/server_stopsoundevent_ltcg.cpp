// src: RTTI (.?AVCSoundControllerImp@@ @ server.dll:0x958c40, .?AVCPointValueRemapper@@ @ server.dll:0x90d4f0,
//      .?AVCSosFilterStopSoundEventInfo_t@@ / .?AVCSosStopSoundEventInfo_t@@ / .?AVCSosEventInfo_t@@ /
//      .?AVCSosFilterInfo_t@@ / .?AVCSosCopyRecipientFilter@@ / .?AVCReliableBroadcastRecipientFilter@@ /
//      .?AVCBroadcastRecipientFilter@@ / .?AVCRecipientFilter@@ @ server.dll:0x3f5a40);
//      schema (work/schemas/server.dll.json: CSoundPatch 0x90, CPointValueRemapper 0x640);
//      public Source SDK 2013 game/shared/soundenvelope.cpp CSoundControllerImp::SystemReset.
// Canonical /GL LTCG group: area=game/engine (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).
// Members (all 3 byte-identical in this link):
//   - server.dll:0x3f5a40 (380 B, 4 chunks) StopSoundEvent (unused first param dropped by /GL dead-arg elimination)
//   - server.dll:0x958c40 (147 B, 5 chunks) CSoundControllerImp::SystemReset
//   - server.dll:0x90d4f0 (88 B)            CPointValueRemapper::InputDisable
#include <stddef.h>
#include <stdint.h>

#include "source2/server_point_value_remapper.h"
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

// server.dll:0x90d4f0 (88 B)
void CPointValueRemapper::InputDisable(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value) {
    (void)pCaller;
    (void)pContext;
    (void)pActivator;
    (void)value;
    if (m_bDisabled == true) {
        return;
    }
    NetworkVarStateChanged<CPointValueRemapper>(&m_bDisabled, offsetof(CPointValueRemapper, m_bDisabled), ChangeAccessorFieldPathIndex_t());
    m_bDisabled = true;
    SoundEventHandle_t* pLoopSound = reinterpret_cast<SoundEventHandle_t*>(&m_sndMovingLoop);
    if (pLoopSound->m_nGuid) {
        StopSoundEvent(this, *pLoopSound);
        pLoopSound->m_nGuid = 0;
    }
}
