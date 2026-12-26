// src: RTTI (.?AVC_EconEntity@@, .?AVC_BaseFlex@@, .?AVC_BaseEntity@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_EconEntity method (1 RVA in client.dll):
//   ForwardEconModelDraw (0x8e13e0, 179 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct CEconEntityEventHelpers {
    static int32_t QueryModelFlag(void* pModel); // src: client.dll:0xaee530
};

// client.dll:0x8e13e0 (179 B)
void* C_EconEntity::ForwardEconModelDraw(void* pA, int32_t nB, void* pC, void* pD) {
    if (GetModel() && CEconEntityEventHelpers::QueryModelFlag(GetModel()) != 0) {
        CGameSceneNode* pParentNode = m_pGameSceneNode->m_pParent;
        C_BaseEntity* pParentOwner = pParentNode ? static_cast<C_BaseEntity*>(pParentNode->m_pOwner) : nullptr;
        C_BaseFlex* pParentFlex = dynamic_cast<C_BaseFlex*>(pParentOwner);
        if (pParentFlex) {
            return pParentFlex->DrawEconModel(pA, nB, pC, pD);
        }
    }
    return GetModel();
}
