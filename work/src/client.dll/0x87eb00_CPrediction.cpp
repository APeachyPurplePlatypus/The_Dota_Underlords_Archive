// src: RTTI (.?AVCPrediction@@, .?AVIPrediction@@ in client.dll)
// Reconstructed Source 2 CPrediction::SetLocalViewAngles (client.dll:0x882350, 174 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_prediction.h"

// client.dll:0x882350 (174 B)
void CPrediction::SetLocalViewAngles(int32_t nSlot, const void* pAngles, const void* pVec) {
    CPredLocalPlayer* pPlayer = (nSlot == -1) ? g_apPredPlayers[0] : g_apPredPlayers[nSlot];
    if (!pPlayer) {
        return;
    }
    pPlayer->m_pSceneNode->SetAngles(pAngles);
    pPlayer->SetViewAngles(pVec);
    CPredEntityIdentity* pIdent = pPlayer->m_pEntity;
    uint8_t* pCompData = pIdent->m_pComponentData;
    CPredCompHolder* pHolder;
    if (pCompData) {
        uint16_t nOff = pIdent->m_pClass->m_pComponentOffsets[g_nPredCompIndex];
        if (nOff != 0xffffu) {
            pHolder = *static_cast<CPredCompHolder**>(static_cast<void*>(pCompData + nOff));
        } else {
            pHolder = nullptr;
        }
    } else {
        pHolder = nullptr;
    }
    CPredCompSub* pSub = pHolder->m_pSub;
    pSub->m_pObj70->UpdateA();
    pSub->m_pObj40->ApplyState(pSub->m_pObj70->GetState());
}
