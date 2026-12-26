// src: RTTI (.?AVC_BaseFlex@@ in client.dll, vtable 0xe61dd8)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseFlex virtual method (1 RVA in client.dll):
//   OnClearAnimation (0x264070, 86 B, slot 266).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct FlexSoundGuid_t {
    SoundEventGuid_t m_hGuid;
    int32_t m_nFlags;
};

struct FlexAnimClearState_t {
    void* m_pEventData;               // +0x00
    uint8_t m_OpaqueHeader[0x40];     // +0x08..+0x48 // RULE-EXCEPTION: filler-member, opaque animation clear event struct before m_nEventType (+0x48)
    int32_t m_nEventType;             // +0x48
};
static_assert(offsetof(FlexAnimClearState_t, m_nEventType) == 0x48, "FlexAnimClearState_t::m_nEventType offset");

struct CFlexAnimHelpers {
    static FlexSoundGuid_t* LookupAnimSoundGuid(void* pEventData); // src: client.dll:0xa39150
};

static inline void StopFlexSoundGuid(FlexSoundGuid_t* pGuid) {
    if (pGuid->m_hGuid.m_nGuid != 0) {
        g_pSoundEmitterSystem->StopSoundGuid(pGuid->m_hGuid);
        pGuid->m_hGuid.m_nGuid = 0;
        pGuid->m_nFlags = -1;
    }
}

// client.dll:0x264070 (86 B, slot 266)
bool C_BaseFlex::OnClearAnimation(void* pState, int nArg2, bool bClear) {
    (void)nArg2;
    FlexAnimClearState_t* pClear = static_cast<FlexAnimClearState_t*>(pState);
    if (pClear->m_nEventType == 0 && bClear) {
        if (CFlexAnimHelpers::LookupAnimSoundGuid(pClear->m_pEventData)->m_hGuid.m_nGuid != 0) {
            StopFlexSoundGuid(CFlexAnimHelpers::LookupAnimSoundGuid(pClear->m_pEventData));
        }
    }
    return true;
}
