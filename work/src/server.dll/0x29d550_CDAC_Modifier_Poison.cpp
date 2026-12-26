// src: RTTI (.?AVCDAC_Modifier_Poison@@, .?AVCDAC_Ability@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x29d550, 0x29d820 via work/include/source2/server_modifier_poison.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Poison game methods (2 RVAs / 446 B):
//   OnIntervalThink (0x29d550, 357 B), SetStackCount (0x29d820, 89 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_modifier_poison.h"

namespace {
inline CEntityIdentity* Poison_GetIdentity(uint32_t nIdx) {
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

// forceinline: Source 2 CHandle::Get() FORCEINLINE inlined at modifier handle dereferences (server.dll:0x29d550)
__forceinline CBaseEntity* Poison_ResolveEntity(CBaseHandle h) {
    uint32_t nHandle = h.m_Index;
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* pId = Poison_GetIdentity(nEntry);
    if (pId && pId->m_EHandle == nHandle) {
        return pId->m_pInstance;
    }
    return nullptr;
}

// forceinline: Source 2 CHandle<CDAC_NPC>::Get() FORCEINLINE inlined at modifier NPC dereferences (server.dll:0x29d550)
__forceinline CBaseEntity* Poison_ResolveNPC(CBaseHandle h) {
    CBaseEntity* pEnt = Poison_ResolveEntity(h);
    if (pEnt) {
        return pEnt->m_bIsDACNPC ? pEnt : nullptr;
    }
    return nullptr;
}
} // namespace

// server.dll:0x29d550 (357 B)
void CDAC_Modifier_Poison::OnIntervalThink() {
    float flDamage = static_cast<float>(GetStackCount() * 15) * gpGlobals->m_flTickInterval;
    CBaseEntity* pAbEnt = Poison_ResolveEntity(m_hAbility);
    CDAC_Ability* pAbility = pAbEnt ? dynamic_cast<CDAC_Ability*>(pAbEnt) : nullptr;
    CBaseEntity* pParent = Poison_ResolveNPC(m_hParent);
    CBaseEntity* pCaster = Poison_ResolveNPC(m_hCaster);
    Server_PoisonApplyDamage(pCaster, pParent, pAbility, flDamage, 1, 0x5200, 0);
}

// server.dll:0x29d820 (89 B)
void CDAC_Modifier_Poison::SetStackCount(int32_t nStackCount) {
    int32_t nClamped;
    if (nStackCount > 5) {
        nClamped = 5;
    } else if (nStackCount < 0) {
        nClamped = 0;
    } else {
        nClamped = nStackCount;
    }
    int32_t nOld = m_iStackCount;
    m_iStackCount = nClamped;
    OnStackCountChanged(nOld);
    if (IsTracked()) {
        Server_PoisonNotifyStackChanged(g_pPoisonGameRules, this);
    }
    Server_PoisonUpdateEffect(this);
}
