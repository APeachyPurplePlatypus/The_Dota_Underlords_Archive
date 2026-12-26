// src: RTTI (.?AVCDAC_Modifier_Synergy_Dwarf@@ in server.dll:0x33f160, 250 B)
//      server.dll:0x2b0a60 (GetDwarfSynergyTier)
// Update modifier state flags for the Dwarf synergy tier.

#include "include/dac_modifier_events.h"

extern int32_t GetDwarfSynergyTier(CDAC_NPC* pUnit); // src: server.dll:0x2b0a60

struct ModifierStatePair {
    uint64_t m_nEnabled;  // +0x00
    uint64_t m_nDisabled; // +0x08

    void EnableBit(uint64_t bit) {
        m_nEnabled |= bit;
        m_nDisabled &= ~bit;
    }
};

struct DwarfUnitSub608 {
    uint8_t m_aHead[0x28]; // +0x00..+0x28 // RULE-EXCEPTION: filler-member, opaque unit data before +0x28
    int32_t m_nKind;       // +0x28
};

class CDAC_Modifier_Synergy_Dwarf : public CDAC_Modifier {
public:
    void CheckState(ModifierStatePair& state); // src: server.dll:0x33f160 (250 B)
};

// src: RTTI + disasm (server.dll:0x33f160, 250 B)
void CDAC_Modifier_Synergy_Dwarf::CheckState(ModifierStatePair& state) {
    if (GetDwarfSynergyTier(GetModifierParent(this)) == 1) {
        state.EnableBit(0x800000ULL);
        CDAC_NPC* pParent = GetModifierParent(this);
        if (pParent) {
            DwarfUnitSub608* pSub = *reinterpret_cast<DwarfUnitSub608* const*>(
                reinterpret_cast<const uint8_t*>(pParent) + 0x608);
            if (pSub->m_nKind == 1) {
                state.EnableBit(0x200ULL);
            }
        }
    }
}
