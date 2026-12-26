// Link-time (/GL) group: C_DAC_Wearable::SetWearableModel, linked with the base method it expands (client.dll:0x9358b0) and
// with CRenderCallbackManager::MarkChanged (client.dll:0x2d3040), whose object argument the link drops.
// src: RTTI .?AVC_DAC_Wearable@@ slot 205; schema CModelState::m_nForceLOD
#include "../client.dll/0x8e0b20_C_EconWearable_StraightLine.cpp"
#include "source2/client_dac_wearable.h"
#include "source2/client_entity_model.h"
#include "source2/client_render_callbacks.h"

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

// The entry keeps the LOD in the layers 0..2. guess: names
static inline void SetEntryForceLOD(void* hRenderCallback, int8_t nForceLOD) {
    RenderCallbackEntry_t* pEntry = static_cast<RenderCallbackEntry_t*>(hRenderCallback);
    switch (pEntry->m_nLayer) {
    case 0:
    case 1:
    case 2:
        if (pEntry->m_nForceLOD != nForceLOD) {
            pEntry->m_nForceLOD = nForceLOD;
            if (pEntry->m_bEnabled && pEntry->m_bRegistered)
                g_RenderCallbackManager.MarkChanged(pEntry);
        }
        break;
    }
}

static inline void SetModelStateForceLOD(CModelState* pModelState, int8_t nForceLOD) {
    if (pModelState->m_nForceLOD != nForceLOD) {
        pModelState->m_nForceLOD = nForceLOD;
        if (pModelState->m_hRenderCallback)
            SetEntryForceLOD(pModelState->m_hRenderCallback, nForceLOD);
    }
}

// client.dll:0x6318b0 (213 B)
void C_DAC_Wearable::SetWearableModel(WearableModelArg_t arg1, WearableModelArg_t arg2) {
    C_EconWearable::SetWearableModel(arg1, arg2);
    SetModelStateForceLOD(&static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim())->m_modelState, 1);
    UpdateWearableVisibility();
}
