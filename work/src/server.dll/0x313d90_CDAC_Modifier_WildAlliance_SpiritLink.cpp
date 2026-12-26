// src: RTTI (.?AVCDAC_Modifier_WildAlliance_SpiritLink@@ in server.dll:0x313d90, 191 B)
//      server.dll:0x2a2d00 (CDAC_Modifier::Destroy)
//      Event handler: if params.GetTarget() is in m_vecLinkedUnits (+0x848), destroys self.

#include "include/dac_modifier_events.h"

class CDAC_Modifier_WildAlliance_SpiritLink : public CDAC_Modifier {
public:
    void Destroy(bool bForce); // src: server.dll:0x2a2d00
    CModifierFunctionResult OnUnitDeath(const CModifierParams& params); // src: server.dll:0x313d90 (guess name)

    uint64_t m_nReserved840;               // +0x840 (guess name)
    CUtlVector<CDAC_NPC*> m_vecLinkedUnits;// +0x848 (guess name)
};
static_assert(offsetof(CDAC_Modifier_WildAlliance_SpiritLink, m_vecLinkedUnits) == 0x848, "m_vecLinkedUnits");

// server.dll:0x313d90 (191 B)
CModifierFunctionResult CDAC_Modifier_WildAlliance_SpiritLink::OnUnitDeath(const CModifierParams& params) {
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hunit));
    if (m_vecLinkedUnits.Find(pUnit) >= 0) {
        Destroy(false);
    }
    return 0.0f;
}
