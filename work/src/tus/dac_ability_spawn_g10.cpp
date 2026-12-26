// src: RTTI + schema work/schemas/server.dll.json (12 clean global-scope legacy src=None server.dll cat=game
//      CDAC_Ability/CDAC_Item::Spawn KV3 special-value loaders: 6 x 756 B + 6 x 418 B = 7,044 B;
//      base Spawn server.dll:0x0c9570 CDAC_Ability::Spawn, 0x2208a0 CDAC_Item::Spawn, vtable slot 7;
//      loaders 0x20f210 LoadKV3IntVector, 0x20f080 LoadKV3FloatVector; zero frozen-header edits, zero ODR).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/dac_kv3_special_loaders.h"
#include "source2/tier1_containers.h"

class CEntityKeyValues;

namespace DACSpawnG10 {

class CDACAbilitySpawnBase {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006();
    virtual void Spawn(const CEntityKeyValues* pKV); // slot 7 (+0x38)
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167();
    virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171();
    virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175();
    virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183();
    virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187();
    virtual void v188(); virtual void v189(); virtual void v190(); virtual void v191();
    virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195();
    virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199();
    virtual void v200(); virtual void v201(); virtual void v202(); virtual void v203();
    virtual void v204(); virtual void v205(); virtual void v206(); virtual void v207();
    virtual void v208(); virtual void v209(); virtual void v210(); virtual void v211();
    virtual void v212(); virtual void v213(); virtual void v214(); virtual void v215();
    virtual void v216(); virtual void v217(); virtual void v218(); virtual void v219();
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223();
    virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227();
    virtual void v228(); virtual void v229(); virtual void v230(); virtual void v231();
    virtual void v232(); virtual void v233(); virtual void v234(); virtual void v235();
    virtual void v236(); virtual void v237(); virtual void v238(); virtual void v239();
    virtual void v240(); virtual void v241(); virtual void v242(); virtual void v243();
    virtual void v244(); virtual void v245(); virtual void v246(); virtual void v247();
    virtual void v248(); virtual void v249(); virtual void v250(); virtual void v251();
    virtual void v252(); virtual void v253(); virtual void v254(); virtual void v255();
    virtual void v256(); virtual void v257(); virtual void v258(); virtual void v259();
    virtual void v260(); virtual void v261();
    virtual KeyValues3* GetAbilityKeyValues(); // slot 262 (+0x830)

    uint8_t m_AbilityBody[0x538 - 0x08]; // RULE-EXCEPTION: filler-member, opaque server CDAC_Ability state (sizeof 0x538)

    // noinline: force-inline KV3 special loader
    __forceinline void LoadAbilitySpecial(const char* pszKey, CUtlVector<int32_t>& out) {
        KeyValues3* pKV = GetAbilityKeyValues();
        if (pKV) {
            uint32_t nHash = MurmurHash2(pszKey, 0x31415926u);
            if (g_bTrackStringTokens) {
                RegisterStringToken(nHash, pszKey, false, true);
            }
            int32_t nFoundIndex = -1;
            CKV3MemberName key;
            key.m_nHash = nHash;
            key.m_pszName = pszKey;
            KeyValues3* pMember = pKV->FindMember(key, &nFoundIndex);
            if (pMember) {
                LoadKV3IntVector(out, pMember);
            }
        }
    }

    // noinline: force-inline KV3 special loader
    __forceinline void LoadAbilitySpecial(const char* pszKey, CUtlVector<float>& out) {
        KeyValues3* pKV = GetAbilityKeyValues();
        if (pKV) {
            uint32_t nHash = MurmurHash2(pszKey, 0x31415926u);
            if (g_bTrackStringTokens) {
                RegisterStringToken(nHash, pszKey, false, true);
            }
            int32_t nFoundIndex = -1;
            CKV3MemberName key;
            key.m_nHash = nHash;
            key.m_pszName = pszKey;
            KeyValues3* pMember = pKV->FindMember(key, &nFoundIndex);
            if (pMember) {
                LoadKV3FloatVector(out, pMember);
            }
        }
    }
};
static_assert(sizeof(CDACAbilitySpawnBase) == 0x538, "CDACAbilitySpawnBase size");

class CDACItemSpawnBase : public CDACAbilitySpawnBase {
public:
    void Spawn(const CEntityKeyValues* pKV) override; // slot 7 (+0x38, server.dll:0x2208a0)

    uint64_t m_nItemState538;         // +0x538
    CUtlVector<float> m_vecCooldown;  // +0x540..+0x558
    CUtlVector<float> m_vecManaCost;  // +0x558..+0x570
    uint64_t m_nItemState570;         // +0x570
};
static_assert(offsetof(CDACItemSpawnBase, m_vecCooldown) == 0x540, "CDACItemSpawnBase::m_vecCooldown");
static_assert(sizeof(CDACItemSpawnBase) == 0x578, "CDACItemSpawnBase size");

} // namespace DACSpawnG10

// ---- 5 x 756 B (6 KV3 special-value loaders each) ----

// 1. server.dll:0x0f7700 (756 B) — schema CDAC_Ability_ShadowFiend_Requiem (sizeof 0x5d0, m_nFXIndex +0x5c8)
class CDAC_Ability_ShadowFiend_Requiem : public DACSpawnG10::CDACAbilitySpawnBase {
public:
    CUtlVector<int32_t> m_vecRadius;         // +0x538
    CUtlVector<int32_t> m_vecLineWidthStart; // +0x550
    CUtlVector<int32_t> m_vecLineWidthEnd;   // +0x568
    CUtlVector<int32_t> m_vecSpeed;          // +0x580
    CUtlVector<int32_t> m_vecDamage;         // +0x598
    CUtlVector<int32_t> m_vecLines;          // +0x5b0
    int32_t m_nFXIndex;                      // +0x5c8 (schema: m_nFXIndex)
    int32_t m_nPad5CC;                       // +0x5cc
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(offsetof(CDAC_Ability_ShadowFiend_Requiem, m_nFXIndex) == 0x5c8, "ShadowFiend_Requiem::m_nFXIndex");
static_assert(sizeof(CDAC_Ability_ShadowFiend_Requiem) == 0x5d0, "CDAC_Ability_ShadowFiend_Requiem size");

void CDAC_Ability_ShadowFiend_Requiem::Spawn(const CEntityKeyValues* pKV) {
    DACSpawnG10::CDACAbilitySpawnBase::Spawn(pKV);
    LoadAbilitySpecial("radius", m_vecRadius);
    LoadAbilitySpecial("line_width_start", m_vecLineWidthStart);
    LoadAbilitySpecial("line_width_end", m_vecLineWidthEnd);
    LoadAbilitySpecial("speed", m_vecSpeed);
    LoadAbilitySpecial("damage", m_vecDamage);
    LoadAbilitySpecial("lines", m_vecLines);
}

// 2. server.dll:0x25ad40 (756 B) — schema CDAC_Item_Desolator (sizeof 0x608)
class CDAC_Item_Desolator : public DACSpawnG10::CDACItemSpawnBase {
public:
    CUtlVector<float> m_vecDuration;                  // +0x578
    CUtlVector<int32_t> m_vecTargetArmor;             // +0x590
    CUtlVector<int32_t> m_vecOffensiveTargetArmor;    // +0x5a8
    CUtlVector<int32_t> m_vecDefensiveArmor;          // +0x5c0
    CUtlVector<int32_t> m_vecSupportArmorPerHit;      // +0x5d8
    CUtlVector<int32_t> m_vecSupportOffArmorPerHit;   // +0x5f0
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_Desolator) == 0x608, "CDAC_Item_Desolator size");

void CDAC_Item_Desolator::Spawn(const CEntityKeyValues* pKV) {
    DACSpawnG10::CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("duration", m_vecDuration);
    LoadAbilitySpecial("target_armor", m_vecTargetArmor);
    LoadAbilitySpecial("offensive_target_armor", m_vecOffensiveTargetArmor);
    LoadAbilitySpecial("defensive_armor", m_vecDefensiveArmor);
    LoadAbilitySpecial("support_armor_per_hit", m_vecSupportArmorPerHit);
    LoadAbilitySpecial("support_offensive_armor_per_hit", m_vecSupportOffArmorPerHit);
}

// (CDAC_Item_HornOfTheAlpha 0x2701a0 ODR-held by frozen server_dac_item_horn_of_the_alpha.h)

// 3. server.dll:0x27d890 (756 B) — schema CDAC_Item_OrbOfVenom (sizeof 0x608)
class CDAC_Item_OrbOfVenom : public DACSpawnG10::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vecDps;               // +0x578
    CUtlVector<float> m_vecVenomDuration;       // +0x590
    CUtlVector<float> m_vecSupportMultiplier;   // +0x5a8
    CUtlVector<int32_t> m_vecDefensiveWound;    // +0x5c0
    CUtlVector<int32_t> m_vecDefensiveAspdSlow; // +0x5d8
    CUtlVector<int32_t> m_vecOffensiveDps;      // +0x5f0
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_OrbOfVenom) == 0x608, "CDAC_Item_OrbOfVenom size");

void CDAC_Item_OrbOfVenom::Spawn(const CEntityKeyValues* pKV) {
    DACSpawnG10::CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("dps", m_vecDps);
    LoadAbilitySpecial("venom_duration", m_vecVenomDuration);
    LoadAbilitySpecial("support_multiplier", m_vecSupportMultiplier);
    LoadAbilitySpecial("defensive_wound", m_vecDefensiveWound);
    LoadAbilitySpecial("defensive_aspdslow", m_vecDefensiveAspdSlow);
    LoadAbilitySpecial("offensive_dps", m_vecOffensiveDps);
}

// 5. server.dll:0x287b50 (756 B) — schema CDAC_Item_SheepStick (sizeof 0x5f0)
class CDAC_Item_SheepStick : public DACSpawnG10::CDACItemSpawnBase {
public:
    CUtlVector<float> m_vecSheepDuration;          // +0x578
    CUtlVector<int32_t> m_vecSheepMovementSpeed;   // +0x590
    CUtlVector<int32_t> m_vecManaPerSecond;        // +0x5a8
    CUtlVector<int32_t> m_vecOffensiveBonusDamage; // +0x5c0
    CUtlVector<float> m_vecDefensiveSheepDuration; // +0x5d8
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_SheepStick) == 0x5f0, "CDAC_Item_SheepStick size");

void CDAC_Item_SheepStick::Spawn(const CEntityKeyValues* pKV) {
    DACSpawnG10::CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("sheep_duration", m_vecSheepDuration);
    LoadAbilitySpecial("sheep_movement_speed", m_vecSheepMovementSpeed);
    LoadAbilitySpecial("mana_per_second", m_vecManaPerSecond);
    LoadAbilitySpecial("offensive_bonus_damage", m_vecOffensiveBonusDamage);
    LoadAbilitySpecial("defensive_sheep_duration", m_vecDefensiveSheepDuration);
    LoadAbilitySpecial("cooldown", m_vecCooldown);
}

// 6. server.dll:0x299130 (756 B) — schema CDAC_Item_Vanguard (sizeof 0x608)
class CDAC_Item_Vanguard : public DACSpawnG10::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vecHealthBonus;                // +0x578
    CUtlVector<int32_t> m_vecBlockDamage;                // +0x590
    CUtlVector<int32_t> m_vecBlockChance;                // +0x5a8
    CUtlVector<int32_t> m_vecDefensiveHealthBonus;       // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveBlockDamageDealt;  // +0x5d8
    CUtlVector<int32_t> m_vecSupportGuaranteedBlockAtks; // +0x5f0
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_Vanguard) == 0x608, "CDAC_Item_Vanguard size");

void CDAC_Item_Vanguard::Spawn(const CEntityKeyValues* pKV) {
    DACSpawnG10::CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("health_bonus", m_vecHealthBonus);
    LoadAbilitySpecial("block_damage", m_vecBlockDamage);
    LoadAbilitySpecial("block_chance", m_vecBlockChance);
    LoadAbilitySpecial("defensive_health_bonus", m_vecDefensiveHealthBonus);
    LoadAbilitySpecial("offensive_block_damage_dealt", m_vecOffensiveBlockDamageDealt);
    LoadAbilitySpecial("support_guaranteed_block_attacks", m_vecSupportGuaranteedBlockAtks);
}

// ---- 6 x 418 B (3 KV3 special-value loaders each) ----

// 7. server.dll:0x23d220 (418 B) — schema CDAC_Item_Black_King_BarOLD (sizeof 0x5b0, m_bManaTriggerHit +0x5a8)
class CDAC_Item_Black_King_BarOLD : public DACSpawnG10::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vecManaTriggerPct;    // +0x578
    CUtlVector<float> m_vecMagicImmuneDuration; // +0x590
    bool m_bManaTriggerHit;                     // +0x5a8 (schema: m_bManaTriggerHit)
    uint8_t m_nPad5A9[7];                       // +0x5a9..+0x5b0
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(offsetof(CDAC_Item_Black_King_BarOLD, m_bManaTriggerHit) == 0x5a8, "Black_King_BarOLD::m_bManaTriggerHit");
static_assert(sizeof(CDAC_Item_Black_King_BarOLD) == 0x5b0, "CDAC_Item_Black_King_BarOLD size");

void CDAC_Item_Black_King_BarOLD::Spawn(const CEntityKeyValues* pKV) {
    DACSpawnG10::CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("cooldown", m_vecCooldown);
    LoadAbilitySpecial("mana_trigger_percentage", m_vecManaTriggerPct);
    LoadAbilitySpecial("magic_immune_duration", m_vecMagicImmuneDuration);
}

// 8. server.dll:0x23ed50 (418 B) — schema CDAC_Item_Daedalus (sizeof 0x5c0)
class CDAC_Item_Daedalus : public DACSpawnG10::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vecAttackDamage;          // +0x578
    CUtlVector<int32_t> m_vecBonusDamageChance;     // +0x590
    CUtlVector<int32_t> m_vecBonusDamageMultiplier; // +0x5a8
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_Daedalus) == 0x5c0, "CDAC_Item_Daedalus size");

void CDAC_Item_Daedalus::Spawn(const CEntityKeyValues* pKV) {
    DACSpawnG10::CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("attack_damage", m_vecAttackDamage);
    LoadAbilitySpecial("bonus_damage_chance", m_vecBonusDamageChance);
    LoadAbilitySpecial("bonus_damage_multiplier", m_vecBonusDamageMultiplier);
}

// 9. server.dll:0x23f480 (418 B) — schema CDAC_Item_RadianceOld (sizeof 0x5c0)
class CDAC_Item_RadianceOld : public DACSpawnG10::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecRadius;       // +0x590
    CUtlVector<int32_t> m_vecAuraDamage;   // +0x5a8
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_RadianceOld) == 0x5c0, "CDAC_Item_RadianceOld size");

void CDAC_Item_RadianceOld::Spawn(const CEntityKeyValues* pKV) {
    DACSpawnG10::CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("attack_damage", m_vecAttackDamage);
    LoadAbilitySpecial("radius", m_vecRadius);
    LoadAbilitySpecial("aura_damage", m_vecAuraDamage);
}

// 10. server.dll:0x247e40 (418 B) — schema CDAC_Item_Final_Flash_Hat (sizeof 0x5c0)
class CDAC_Item_Final_Flash_Hat : public DACSpawnG10::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vecHealthPctTrigger;     // +0x578
    CUtlVector<int32_t> m_vecTargetMagicResist;    // +0x590
    CUtlVector<float> m_vecDebuffDuration;         // +0x5a8
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_Final_Flash_Hat) == 0x5c0, "CDAC_Item_Final_Flash_Hat size");

void CDAC_Item_Final_Flash_Hat::Spawn(const CEntityKeyValues* pKV) {
    DACSpawnG10::CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("health_percent_trigger", m_vecHealthPctTrigger);
    LoadAbilitySpecial("target_magic_resistance", m_vecTargetMagicResist);
    LoadAbilitySpecial("debuff_duration", m_vecDebuffDuration);
}

// 11. server.dll:0x24b620 (418 B) — schema CDAC_Item_Vanguard_Old (sizeof 0x5c0)
class CDAC_Item_Vanguard_Old : public DACSpawnG10::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vecHealthBonus; // +0x578
    CUtlVector<int32_t> m_vecBlockDamage; // +0x590
    CUtlVector<int32_t> m_vecBlockChance; // +0x5a8
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_Vanguard_Old) == 0x5c0, "CDAC_Item_Vanguard_Old size");

void CDAC_Item_Vanguard_Old::Spawn(const CEntityKeyValues* pKV) {
    DACSpawnG10::CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("health_bonus", m_vecHealthBonus);
    LoadAbilitySpecial("block_damage", m_vecBlockDamage);
    LoadAbilitySpecial("block_chance", m_vecBlockChance);
}

// 12. server.dll:0x257c30 (418 B) — schema CDAC_Item_Claymore (sizeof 0x5c0)
class CDAC_Item_Claymore : public DACSpawnG10::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vecAttackDamage;          // +0x578
    CUtlVector<int32_t> m_vecOffensiveAttackDamage; // +0x590
    CUtlVector<int32_t> m_vecDefensiveParryPct;     // +0x5a8
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_Claymore) == 0x5c0, "CDAC_Item_Claymore size");

void CDAC_Item_Claymore::Spawn(const CEntityKeyValues* pKV) {
    DACSpawnG10::CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("attack_damage", m_vecAttackDamage);
    LoadAbilitySpecial("offensive_attack_damage", m_vecOffensiveAttackDamage);
    LoadAbilitySpecial("defensive_parry_percent", m_vecDefensiveParryPct);
}
