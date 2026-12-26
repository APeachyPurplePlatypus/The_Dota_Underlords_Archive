// src: RTTI (.?AVC_BaseEntity@@ in client.dll;
//      str "Physics_SimulateEntity" @ 0xe8c5a8, str "Client Game" @ 0xe8c718;
//      imp:tier0.dll!g_VProfCurrentProfile, imp:tier0.dll!?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z,
//      imp:tier0.dll!?ExitScope@CVProfile@@QEAAXXZ)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseEntity methods (4 RVAs in client.dll):
//   RenderableToWorldTransform (0x7c61e0, 63 B), GetRenderTransform (0x7c6c30, 85 B),
//   SetPredictable (0x7cb230, 119 B),
//   PhysicsSimulateProfiled (0x872940, 140 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

class CVProfile {
public:
    __declspec(dllimport) void EnterScope(const char* pszName, int detailLevel, const char* pBudgetGroupName, bool bAssertAccounted, int budgetFlags);
    __declspec(dllimport) void ExitScope();

    uint8_t m_OpaqueVProfHeader[0x1020]; // RULE-EXCEPTION: filler-member, opaque tier0 CVProfile layout before m_enabled (+0x1020)
    int32_t m_enabled;                   // +0x1020
};
static_assert(offsetof(CVProfile, m_enabled) == 0x1020, "CVProfile::m_enabled offset");
extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;

struct VProfConVarInt {
    uint8_t m_OpaqueHeader[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque ConVar prefix before m_nValue (+0x58)
    int32_t m_nValue;             // +0x58
};
static_assert(offsetof(VProfConVarInt, m_nValue) == 0x58, "VProfConVarInt::m_nValue offset");

extern Vector g_vecRenderOriginRef;      // src: client.dll:0x104a860
extern VProfConVarInt* g_pVProfEntName;  // src: client.dll:0x1175558

struct CBaseEntityWave13Helpers {
    static void MatrixToTransform(const void* pMat3x4, void* pOut); // src: client.dll:0xada1c0
    static void OnPredictableChanged(C_BaseEntity* pEnt);           // src: client.dll:0x7c3ab0
    static void PropagatePredictable(C_BaseEntity* pEnt);           // src: client.dll:0x7c3df0
};

static inline void EnsureWorldTransformFresh(CGameSceneNode* pNode) {
    if (pNode->m_nWorldSpaceDirtyFlags != 0 || *reinterpret_cast<const Vector*>(pNode->m_vRenderOrigin) != g_vecRenderOriginRef) {
        pNode->UpdateWorldTransform();
    }
}

// client.dll:0x7c61e0 (63 B)
const void* C_BaseEntity::RenderableToWorldTransform() {
    CGameSceneNode* pNode = m_pGameSceneNode;
    EnsureWorldTransformFresh(pNode);
    return pNode->m_mNodeToWorld;
}

// client.dll:0x7c6c30 (85 B)
bool C_BaseEntity::GetRenderTransform(void* pUnused, void* pOut) {
    (void)pUnused;
    CGameSceneNode* pNode = m_pGameSceneNode;
    EnsureWorldTransformFresh(pNode);
    CBaseEntityWave13Helpers::MatrixToTransform(pNode->m_mNodeToWorld, pOut);
    return true;
}

// client.dll:0x7cb230 (119 B)
void C_BaseEntity::SetPredictable(bool bPredictable) {
    if (bPredictable != m_bPredictable) {
        m_bPredictable = bPredictable;
        m_NetworkTransmitComponent[0x17a] = 1;
        m_NetworkTransmitComponent[0x1ba] = 1;
        m_NetworkTransmitComponent[0x1fa] = 1;
        CBaseEntityWave13Helpers::OnPredictableChanged(this);
        CGameSceneNode* pChildNode = static_cast<CGameSceneNode*>(m_pGameSceneNode->m_pChild);
        C_BaseEntity* pChild = pChildNode ? static_cast<C_BaseEntity*>(pChildNode->m_pOwner) : nullptr;
        while (pChild) {
            CBaseEntityWave13Helpers::PropagatePredictable(pChild);
            CGameSceneNode* pNextNode = pChild->m_pGameSceneNode->m_pNextSibling;
            pChild = pNextNode ? static_cast<C_BaseEntity*>(pNextNode->m_pOwner) : nullptr;
        }
    }
}

// client.dll:0x872940 (140 B)
void C_BaseEntity::PhysicsSimulateProfiled() {
    const char* pszScopeName;
    if (g_pVProfEntName->m_nValue == 0) {
        pszScopeName = "Physics_SimulateEntity";
    } else {
        pszScopeName = static_cast<CEntityClassInfo*>(m_pEntity->m_pClass)->m_pDescriptor->m_pszName;
    }
    if (g_VProfCurrentProfile.m_enabled != 0) {
        g_VProfCurrentProfile.EnterScope(pszScopeName, 0, "Client Game", false, 4);
        PhysicsSimulate();
        g_VProfCurrentProfile.ExitScope();
    } else {
        PhysicsSimulate();
    }
}
