// src: RTTI (.?AVCDAC_Modifier_Spiderling_Passive@@ in server.dll:0x14f2d0, 236 B)
//      server.dll:0x2bce50 (unit passive helper)
// Check modifier state for Spiderling passive; invokes helper when parent is alive.

#include "include/dac_modifier_events.h"

extern void SpiderlingPassive_Apply(CDAC_NPC* pParent); // src: server.dll:0x2bce50

struct ModifierStatePair {
    uint64_t m_nEnabled;  // +0x00
    uint64_t m_nDisabled; // +0x08
};

class CDAC_Modifier_Spiderling_Passive : public CDAC_Modifier {
public:
    ModifierStatePair CheckState(); // src: server.dll:0x14f2d0 (236 B)
};

// src: RTTI + disasm (server.dll:0x14f2d0, 236 B)
ModifierStatePair CDAC_Modifier_Spiderling_Passive::CheckState() {
    if (GetModifierParent(this)->IsAlive()) {
        SpiderlingPassive_Apply(GetModifierParent(this));
    }
    ModifierStatePair out;
    out.m_nEnabled = 1ULL;
    out.m_nDisabled = 0ULL;
    return out;
}
