#pragma once
// src: RTTI CDAC_Modifier_Synergy_Goblin (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdca768, 97 slots); size 0x8b8 from
//      the factory server.dll:0x36aae0; vector members from the keys that OnCreated reads.
#include "../../src/server.dll/include/i2_dac_modifier_synergy.h"
#include "particle_index.h"

class CModifierParams;
struct CModifierFunctionResult;

// The synergy is stronger while the team has fewer living units than the other one.
class CDAC_Modifier_Synergy_Goblin : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // slot 68, server.dll:0x334dd0
    void OnDestroy() override;               // slot 71, server.dll:0x3356a0

    // Names from the schema enum modifierfunction (59, 70, 167, 219); slot 75 (0x2f3de0) registers them.
    virtual CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);  // slot 93, server.dll:0x3350b0
    virtual CModifierFunctionResult GetModifierConstantHealthRegen(const CModifierParams& params); // slot 94, server.dll:0x3351b0
    virtual CModifierFunctionResult OnDeath(const CModifierParams& params);                        // slot 95, server.dll:0x335670
    virtual CModifierFunctionResult OnUnitSummoned(const CModifierParams& params);                 // slot 96, server.dll:0x335670

    void UpdateParticle();     // server.dll:0x3352b0. guess: name
    void UpdateDisadvantage(); // server.dll:0x3356e0. guess: name

    CUtlVector<int32_t> m_vecArmorBonus;             // +0x850 str "armor_bonus" (one value per synergy level)
    CUtlVector<int32_t> m_vecArmorBonusDisadvantage; // +0x868 str "armor_bonus_disadvantage"
    CUtlVector<int32_t> m_vecHpRegen;                // +0x880 str "hp_regen"
    CUtlVector<int32_t> m_vecHpRegenDisadvantage;    // +0x898 str "hp_regen_disadvantage"
    bool m_bDisadvantage;                            // +0x8b0 guess: name; the team has fewer units, the "_disadvantage" values are added
    ParticleIndex_t m_nParticleIndex;                 // +0x8b4 guess: name; destroyed by 0x3352b0 and 0x3356a0
};
static_assert(offsetof(CDAC_Modifier_Synergy_Goblin, m_vecArmorBonus) == 0x850, "CDAC_Modifier_Synergy_Goblin::m_vecArmorBonus");
static_assert(offsetof(CDAC_Modifier_Synergy_Goblin, m_bDisadvantage) == 0x8b0, "CDAC_Modifier_Synergy_Goblin::m_bDisadvantage");
static_assert(offsetof(CDAC_Modifier_Synergy_Goblin, m_nParticleIndex) == 0x8b4, "CDAC_Modifier_Synergy_Goblin::m_nParticleIndex");
static_assert(sizeof(CDAC_Modifier_Synergy_Goblin) == 0x8b8, "CDAC_Modifier_Synergy_Goblin size");
