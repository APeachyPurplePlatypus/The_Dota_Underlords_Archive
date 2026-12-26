// src: RTTI (.?AVCDAC_Modifier_Eul_Debuff@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x25e560, 0x25e8c0 via work/include/source2/server_modifier_eul.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Eul_Debuff game methods (2 RVAs / 463 B):
//   UpdateMotion (0x25e560, 268 B), UpdateVerticalMotion (0x25e8c0, 195 B).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_modifier_eul.h"

namespace {
inline CEntityIdentity* Eul_GetIdentity(uint32_t nIdx) {
    uint32_t nChunk = nIdx >> 9;
    if (nChunk >= 64u) {
        return nullptr;
    }
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nChunk];
    if (!pChunk) {
        return nullptr;
    }
    return &pChunk[nIdx & 0x1FFu];
}

// forceinline: Source 2 CHandle<CDAC_NPC>::Get() FORCEINLINE inlined at modifier parent dereferences (server.dll:0x25e560)
__forceinline CBaseEntity* Eul_ResolveParentNPC(const CBaseHandle& h) {
    uint32_t nHandle = h.m_Index;
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* pId = Eul_GetIdentity(nEntry);
    if (pId && pId->m_EHandle == nHandle) {
        CBaseEntity* pEnt = pId->m_pInstance;
        if (pEnt) {
            return pEnt->m_bIsDACNPC ? pEnt : nullptr;
        }
    }
    return nullptr;
}
} // namespace

// server.dll:0x25e560 (268 B)
bool CDAC_Modifier_Eul_Debuff::UpdateMotion(float dt) {
    if (m_bMarkedForDeletion) {
        return false;
    }
    UpdateHorizontalMotion(Eul_ResolveParentNPC(m_hParent), dt);
    UpdateVerticalMotion(Eul_ResolveParentNPC(m_hParent), dt);
    return true;
}

// server.dll:0x25e8c0 (195 B)
void CDAC_Modifier_Eul_Debuff::UpdateVerticalMotion(CBaseEntity* pParent, float dt) {
    (void)dt;
    float flElapsed = m_flElapsed;
    CEulSceneNode* pNode = static_cast<CEulSceneNode*>(static_cast<void*>(pParent->m_pGameSceneNode));
    Server_EulEnsureAbsTransform(pNode);
    Vector vPos = pNode->m_vecAbsOrigin;
    float flBaseZ = m_vStartOrigin.z;
    vPos.z = (static_cast<float>((sin(static_cast<double>(flElapsed) * -5.71198651908656) + 1.0) * 75.0) + 320.0f) * m_flScale + flBaseZ;
    if (!(vPos.z > flBaseZ)) {
        vPos.z = flBaseZ;
    }
    Server_EulSetAbsOrigin(pParent->m_pGameSceneNode, &vPos);
}
