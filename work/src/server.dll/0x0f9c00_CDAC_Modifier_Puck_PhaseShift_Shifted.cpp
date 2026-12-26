// src: RTTI (.?AVCDAC_Modifier_Puck_PhaseShift_Shifted@@ in server.dll:0x0f9c00, 361 B)
//      server.dll:0x2a2d00 (CDAC_Modifier::Destroy)
//      OnCreated/Purge debuffs: removes all non-permanent, non-stun, expire-destroyable debuffs on parent.

#include "include/dac_modifier_events.h"

struct CDAC_ModifierDestroyView {
    void Destroy(bool bForce); // src: server.dll:0x2a2d00
};

struct CDAC_ModifierFlags8AView {
    uint8_t m_aPrefix[0x8a]; // +0x00..+0x8a // RULE-EXCEPTION: filler-member, opaque CDAC_Modifier prefix before flags byte (+0x8a)
    uint8_t m_nFlags8A;      // +0x8a (bit 2 = pending destroy)
};

struct CDAC_ModifierManagerVecView {
    uint8_t m_aPrefix[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque CDAC_ModifierManager prefix before m_vecModifiers (+0x10)
    CUtlVector<CDAC_Modifier*> m_vecModifiers; // +0x10
};

struct CPuckParentView {
    uint8_t m_aPrefix[0x440]; // +0x00..+0x440 // RULE-EXCEPTION: filler-member, opaque CDAC_NPC prefix before m_pModifierManager (+0x440)
    CDAC_ModifierManagerVecView* m_pModifierManager; // +0x440
};

class CDAC_Modifier_Puck_PhaseShift_Shifted : public CDAC_Modifier {
public:
    void PurgeDebuffs(); // src: server.dll:0x0f9c00 (guess name)
};

struct CDAC_ModifierFlagsView : public CDAC_Modifier {
    bool HasDestroyFlag() const {
        return (m_iPaddingToMakeSchemaHappy2 & (1 << 18)) != 0;
    }
};

// server.dll:0x0f9c00 (361 B)
void CDAC_Modifier_Puck_PhaseShift_Shifted::PurgeDebuffs() {
    GetModifierAbility(this);
    CDAC_NPC* pParent = GetModifierParent(this);
    auto* pMgr = reinterpret_cast<const CPuckParentView*>(pParent)->m_pModifierManager;
    for (int i = pMgr->m_vecModifiers.Count() - 1; i >= 0; --i) {
        auto* pMgrCur = reinterpret_cast<const CPuckParentView*>(pParent)->m_pModifierManager;
        if (i >= pMgrCur->m_vecModifiers.Count()) {
            continue;
        }
        CDAC_Modifier* pMod = pMgrCur->m_vecModifiers[i];
        if (!pMod || (reinterpret_cast<const CDAC_ModifierFlags8AView*>(pMod)->m_nFlags8A & 0x04) != 0) {
            continue;
        }
        if (pMod->IsPermanent()) {
            continue;
        }
        if (pMod->DestroyOnExpire() && pMod->IsDebuff()) {
            pMod->IsDebuff();
            if (!pMod->IsStunDebuff()) {
                reinterpret_cast<CDAC_ModifierDestroyView*>(pMod)->Destroy(true);
            }
        }
    }
}
