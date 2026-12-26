#pragma once
#include "dac_modifier.h"

// Modifiers of the barrier and shield items and of their relatives. src: RTTI and vtable of each class (server.dll); the keys that
// OnCreated and OnRefresh read. guess: member names, taken from the keys.

class CDAC_Modifier_Pipe_BarrierOLD : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // slot 68, server.dll:0x24db20
    void OnRefresh(KeyValues* pKV) override; // slot 69, server.dll:0x24dcd0
    CModifierFunctionResult GetModifierIncomingSpellDamageConstant(const CModifierParams& params); // server.dll:0x24dd10

    int32_t m_nBarrierRemaining; // +0x840 starts at the amount, reduced by the spell damage that the handler absorbs
    int32_t m_nBarrierAmount;    // +0x844 "barrier_amount" ("barrier_block" on refresh)
};
static_assert(sizeof(CDAC_Modifier_Pipe_BarrierOLD) == 0x848, "CDAC_Modifier_Pipe_BarrierOLD size");

class CDAC_Modifier_OctarineEssence_Shield : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // slot 68, server.dll:0x27d4a0
    void OnRefresh(KeyValues* pKV) override; // slot 69, server.dll:0x27d650
    CModifierFunctionResult GetModifierIncomingSpellDamageConstant(const CModifierParams& params); // server.dll:0x27d690

    int32_t m_nBarrierAmount;    // +0x840 "barrier_amount"
    int32_t m_nBarrierRemaining; // +0x844 starts at the amount, reduced by the spell damage that the handler absorbs
};
static_assert(sizeof(CDAC_Modifier_OctarineEssence_Shield) == 0x848, "CDAC_Modifier_OctarineEssence_Shield size");

class CDAC_Modifier_Pipe_Barrier : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // slot 68, server.dll:0x282d20
    void OnRefresh(KeyValues* pKV) override; // slot 69, server.dll:0x282f10
    CModifierFunctionResult GetModifierIncomingSpellDamageConstant(const CModifierParams& params); // server.dll:0x283360

    int32_t m_nBarrierRemaining;    // +0x840 "barrier_amount", reduced by the spell damage that the handler absorbs
    int32_t m_nBarrierAmount;       // +0x844 copy of the amount
    int32_t m_nOffensiveAoeDamage;  // +0x848 "offensive_aoe_damage"
    int32_t m_nOffensiveAoeRadius;  // +0x84c "offensive_aoe_radius"
};
static_assert(sizeof(CDAC_Modifier_Pipe_Barrier) == 0x850, "CDAC_Modifier_Pipe_Barrier size");

class CDAC_Modifier_Mekansm_Shield_Buff : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // slot 68, server.dll:0x2798f0
    CModifierFunctionResult GetModifierTotal_ConstantBlock(const CModifierParams& params); // server.dll:0x279b60

    int32_t m_nSupportShield; // +0x840 "support_shield"
    float m_flDamageAbsorbed; // +0x844 running sum of the blocked damage
};
static_assert(sizeof(CDAC_Modifier_Mekansm_Shield_Buff) == 0x848, "CDAC_Modifier_Mekansm_Shield_Buff size");

class CDAC_Modifier_Beastmaster_Axe_Stack_Counter : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // slot 68, server.dll:0x12ce70
    CModifierFunctionResult GetModifierBonusDamagePerStack(const CModifierParams& params); // server.dll:0x12d080

    int32_t m_nDamageAmp; // +0x840 "damage_amp", per stack
};

class CDAC_Modifier_Hobgen_MoltenArmor : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // slot 68, server.dll:0x390b80

    int32_t m_nArmor; // +0x840 "armor_per_level" times the rank of the parent
};
static_assert(sizeof(CDAC_Modifier_Hobgen_MoltenArmor) == 0x848, "CDAC_Modifier_Hobgen_MoltenArmor size");
