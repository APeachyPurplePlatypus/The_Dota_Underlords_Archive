// src: RTTI (.?AVCDAC_Modifier_Granny_Lizard_Bazooka@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x16b690 via work/include/source2/server_modifier_granny_bazooka.h);
//      reads server_abilities.h & server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Granny_Lizard_Bazooka kill-event method (1 RVA / 205 B):
//   OnUnitKilled (0x16b690, 205 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_modifier_granny_bazooka.h"

namespace {
inline CEntityIdentity* Granny_GetIdentity(uint32_t nIdx) {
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

// forceinline: Source 2 CHandle<CDAC_NPC>::Get() FORCEINLINE inlined at modifier NPC dereferences (server.dll:0x16b690)
__forceinline CBaseEntity* Granny_ResolveNPC(const CBaseHandle& h) {
    uint32_t nHandle = h.m_Index;
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* pId = Granny_GetIdentity(nEntry);
    if (pId && pId->m_EHandle == nHandle) {
        CBaseEntity* pEnt = pId->m_pInstance;
        if (pEnt && pEnt->m_bIsDACNPC) {
            return pEnt;
        }
    }
    return nullptr;
}
} // namespace

// server.dll:0x16b690 (205 B)
CGrannyEventResult CDAC_Modifier_Granny_Lizard_Bazooka::OnUnitKilled(const CGrannyKillEvent* pEvt) {
    CBaseEntity* pKilled = Granny_ResolveNPC(pEvt->m_hUnit);
    if (pKilled && pKilled == Granny_ResolveNPC(m_hParent)) {
        DAC_Ability_DestroyModifier(static_cast<IDACIntrinsicModifier*>(static_cast<void*>(this)), false);
    }
    CGrannyEventResult res;
    res.m_nStatus = 1;
    res.m_nLo = 0;
    res.m_nHi = 0;
    return res;
}
