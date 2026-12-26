// src: RTTI (.?AVC_DevtestHierarchy@@ in client.dll:0x5ef830, 0x606fe0)
// C_BaseAnimating::GetSoundToken (vtable slot 63) and C_BreakableProp::GetRootPhysicsObjectForBreak (slot 263).

#include "../../include/source2/client_devtest_hierarchy.h"

struct CHierarchyRopesSoundToken {
    uint8_t m_Opaque00[0x28]; // +0x740..+0x768 // RULE-EXCEPTION: filler-member, opaque C_BaseAnimating ropes state before cached sound token (+0x768)
    uint16_t m_nSoundToken;   // +0x768
};
static_assert(offsetof(CHierarchyRopesSoundToken, m_nSoundToken) == 0x28, "CHierarchyRopesSoundToken::m_nSoundToken");

struct CHierarchySkeletonPhys {
    uint8_t m_Opaque00[0x250];          // +0x000..+0x250 // RULE-EXCEPTION: filler-member, opaque CSkeletonInstance prefix before physics group ptr (+0x250)
    IHierarchyPhysicsGroup* m_pPhysGrp; // +0x250
};
static_assert(offsetof(CHierarchySkeletonPhys, m_pPhysGrp) == 0x250, "CHierarchySkeletonPhys::m_pPhysGrp");

uint16_t C_BaseAnimating::GetSoundToken() {
    CHierarchyRopesSoundToken* pToken = static_cast<CHierarchyRopesSoundToken*>(static_cast<void*>(m_Ropes));
    uint16_t nToken = pToken->m_nSoundToken;
    if (nToken == 0) {
        EntIndex_t idx = GetEntityIndex();
        IHierarchySoundTokenMgr* pMgr = &g_HierarchySoundTokenMgr;
        nToken = pMgr->CreateSoundToken(idx.m_nValue);
        pToken->m_nSoundToken = nToken;
    }
    return nToken;
}

void* C_BreakableProp::GetRootPhysicsObjectForBreak() {
    CBodyComponentPtr* pBody = m_CBodyComponent;
    if (!pBody) {
        return nullptr;
    }
    CHierarchySkeletonPhys* pSkel = static_cast<CHierarchySkeletonPhys*>(pBody->m_pSceneNode->GetSkeletonForAnim());
    if (!pSkel) {
        return nullptr;
    }
    IHierarchyPhysicsGroup* pGrp = pSkel->m_pPhysGrp;
    if (!pGrp || pGrp->GetBodyCount() <= 0) {
        return nullptr;
    }
    return pGrp->GetBodyObject(0);
}
