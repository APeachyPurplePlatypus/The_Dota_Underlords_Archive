// src: RTTI + schema work/schemas/server.dll.json (23 clean global-scope legacy src=None server.dll cat=game
//      CDAC_Ability/CDAC_Item::Spawn KV3 special-value loaders: 21 x 638 B + 2 x 295 B = 13,988 B;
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

namespace DACSpawnG9 {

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
    int32_t m_nItemState;             // +0x538
    int32_t m_nTeamNumber;            // +0x53c (schema: CDAC_Item::m_nTeamNumber)
    CUtlVector<float> m_vecCooldown;  // +0x540
    CUtlVector<int32_t> m_vecManaCost;// +0x558
    uint64_t m_nItemMetadata;         // +0x570
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(offsetof(CDACItemSpawnBase, m_nTeamNumber) == 0x53c, "CDACItemSpawnBase::m_nTeamNumber");
static_assert(sizeof(CDACItemSpawnBase) == 0x578, "CDACItemSpawnBase size");

} // namespace DACSpawnG9

// ---- 11 Global-Scope CDAC_Ability_*::Spawn (638 B each, exact schema sizeof & fields) ----

class CDAC_Ability_ChaosKnight_Chaos_Bolt : public DACSpawnG9::CDACAbilitySpawnBase {
public:
    CUtlVector<int32_t> m_vec_damage_min;       // +0x538
    CUtlVector<int32_t> m_vec_damage_max;       // +0x550
    CUtlVector<int32_t> m_vec_stun_min;         // +0x568
    CUtlVector<int32_t> m_vec_stun_max;         // +0x580
    CUtlVector<int32_t> m_vec_chaos_bolt_speed; // +0x598
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Ability_ChaosKnight_Chaos_Bolt) == 0x5b0, "CDAC_Ability_ChaosKnight_Chaos_Bolt size");
void CDAC_Ability_ChaosKnight_Chaos_Bolt::Spawn(const CEntityKeyValues* pKV) {
    CDACAbilitySpawnBase::Spawn(pKV);
    LoadAbilitySpecial("damage_min", m_vec_damage_min);
    LoadAbilitySpecial("damage_max", m_vec_damage_max);
    LoadAbilitySpecial("stun_min", m_vec_stun_min);
    LoadAbilitySpecial("stun_max", m_vec_stun_max);
    LoadAbilitySpecial("chaos_bolt_speed", m_vec_chaos_bolt_speed);
}

class CDAC_Ability_Alchemist_AcidSpray : public DACSpawnG9::CDACAbilitySpawnBase {
public:
    CUtlVector<int32_t> m_vec_radius;          // +0x538
    CUtlVector<float> m_vec_duration;          // +0x550
    CUtlVector<int32_t> m_vec_damage;          // +0x568
    CUtlVector<int32_t> m_vec_armor_reduction; // +0x580
    CUtlVector<float> m_vec_tick_rate;         // +0x598
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Ability_Alchemist_AcidSpray) == 0x5b0, "CDAC_Ability_Alchemist_AcidSpray size");
void CDAC_Ability_Alchemist_AcidSpray::Spawn(const CEntityKeyValues* pKV) {
    CDACAbilitySpawnBase::Spawn(pKV);
    LoadAbilitySpecial("radius", m_vec_radius);
    LoadAbilitySpecial("duration", m_vec_duration);
    LoadAbilitySpecial("damage", m_vec_damage);
    LoadAbilitySpecial("armor_reduction", m_vec_armor_reduction);
    LoadAbilitySpecial("tick_rate", m_vec_tick_rate);
}

class CDAC_Clockwerk_BatteryAssault : public DACSpawnG9::CDACAbilitySpawnBase {
public:
    CUtlVector<int32_t> m_vec_damage;          // +0x538
    CUtlVector<int32_t> m_vec_radius_in_cells; // +0x550
    CUtlVector<float> m_vec_duration;          // +0x568
    CUtlVector<float> m_vec_damage_tick;       // +0x580
    CUtlVector<float> m_vec_stun;              // +0x598
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Clockwerk_BatteryAssault) == 0x5b0, "CDAC_Clockwerk_BatteryAssault size");
void CDAC_Clockwerk_BatteryAssault::Spawn(const CEntityKeyValues* pKV) {
    CDACAbilitySpawnBase::Spawn(pKV);
    LoadAbilitySpecial("damage", m_vec_damage);
    LoadAbilitySpecial("radius_in_cells", m_vec_radius_in_cells);
    LoadAbilitySpecial("duration", m_vec_duration);
    LoadAbilitySpecial("damage_tick", m_vec_damage_tick);
    LoadAbilitySpecial("stun", m_vec_stun);
}

class CDAC_Ability_Warlock_Shadow_Word : public DACSpawnG9::CDACAbilitySpawnBase {
public:
    CUtlVector<int32_t> m_vec_damage_tick;     // +0x538
    CUtlVector<int32_t> m_vec_heal_tick;       // +0x550
    CUtlVector<float> m_vec_duration;          // +0x568
    CUtlVector<float> m_vec_burst_pct;         // +0x580
    CUtlVector<int32_t> m_vec_ally_health_pct; // +0x598
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Ability_Warlock_Shadow_Word) == 0x5b0, "CDAC_Ability_Warlock_Shadow_Word size");
void CDAC_Ability_Warlock_Shadow_Word::Spawn(const CEntityKeyValues* pKV) {
    CDACAbilitySpawnBase::Spawn(pKV);
    LoadAbilitySpecial("damage_tick", m_vec_damage_tick);
    LoadAbilitySpecial("heal_tick", m_vec_heal_tick);
    LoadAbilitySpecial("duration", m_vec_duration);
    LoadAbilitySpecial("burst_pct", m_vec_burst_pct);
    LoadAbilitySpecial("ally_health_pct", m_vec_ally_health_pct);
}

class CDAC_Thunder_Lizard_Bloodlust : public DACSpawnG9::CDACAbilitySpawnBase {
public:
    CUtlVector<int32_t> m_vec_modelscale;           // +0x538
    CUtlVector<int32_t> m_vec_bonus_movement_speed; // +0x550
    CUtlVector<int32_t> m_vec_bonus_attack_speed;   // +0x568
    CUtlVector<int32_t> m_vec_self_bonus;           // +0x580
    CUtlVector<float> m_vec_duration;               // +0x598
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Thunder_Lizard_Bloodlust) == 0x5b0, "CDAC_Thunder_Lizard_Bloodlust size");
void CDAC_Thunder_Lizard_Bloodlust::Spawn(const CEntityKeyValues* pKV) {
    CDACAbilitySpawnBase::Spawn(pKV);
    LoadAbilitySpecial("modelscale", m_vec_modelscale);
    LoadAbilitySpecial("bonus_movement_speed", m_vec_bonus_movement_speed);
    LoadAbilitySpecial("bonus_attack_speed", m_vec_bonus_attack_speed);
    LoadAbilitySpecial("self_bonus", m_vec_self_bonus);
    LoadAbilitySpecial("duration", m_vec_duration);
}

class CDAC_Ability_Broodmother_Spin_Web : public DACSpawnG9::CDACAbilitySpawnBase {
public:
    CUtlVector<float> m_vec_duration;              // +0x538
    CUtlVector<int32_t> m_vec_radius;              // +0x550
    CUtlVector<int32_t> m_vec_debuff_speed;        // +0x568
    CUtlVector<int32_t> m_vec_debuff_attack_speed; // +0x580
    CUtlVector<int32_t> m_vec_debuff_casting_speed;// +0x598
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Ability_Broodmother_Spin_Web) == 0x5b0, "CDAC_Ability_Broodmother_Spin_Web size");
void CDAC_Ability_Broodmother_Spin_Web::Spawn(const CEntityKeyValues* pKV) {
    CDACAbilitySpawnBase::Spawn(pKV);
    LoadAbilitySpecial("duration", m_vec_duration);
    LoadAbilitySpecial("radius", m_vec_radius);
    LoadAbilitySpecial("debuff_speed", m_vec_debuff_speed);
    LoadAbilitySpecial("debuff_attack_speed", m_vec_debuff_attack_speed);
    LoadAbilitySpecial("debuff_casting_speed", m_vec_debuff_casting_speed);
}

class CDAC_Ability_Wisp_Tether : public DACSpawnG9::CDACAbilitySpawnBase {
public:
    CBaseHandle m_hTarget;                           // +0x538 (schema: m_hTarget)
    CUtlVector<int32_t> m_vec_tether_break_distance; // +0x540
    CUtlVector<int32_t> m_vec_tether_pull_distance;  // +0x558
    CUtlVector<int32_t> m_vec_tether_pull_speed;     // +0x570
    CUtlVector<int32_t> m_vec_bonus_attack_speed;    // +0x588
    CUtlVector<int32_t> m_vec_damage_reduction;      // +0x5a0
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(offsetof(CDAC_Ability_Wisp_Tether, m_hTarget) == 0x538, "CDAC_Ability_Wisp_Tether::m_hTarget");
static_assert(sizeof(CDAC_Ability_Wisp_Tether) == 0x5b8, "CDAC_Ability_Wisp_Tether size");
void CDAC_Ability_Wisp_Tether::Spawn(const CEntityKeyValues* pKV) {
    CDACAbilitySpawnBase::Spawn(pKV);
    LoadAbilitySpecial("tether_break_distance", m_vec_tether_break_distance);
    LoadAbilitySpecial("tether_pull_distance", m_vec_tether_pull_distance);
    LoadAbilitySpecial("tether_pull_speed", m_vec_tether_pull_speed);
    LoadAbilitySpecial("bonus_attack_speed", m_vec_bonus_attack_speed);
    LoadAbilitySpecial("damage_reduction", m_vec_damage_reduction);
}

class CDAC_Ability_Earth_Spirit_Geomagnetic_Grip : public DACSpawnG9::CDACAbilitySpawnBase {
public:
    int32_t m_iProjectile;                    // +0x538 (schema: m_iProjectile)
    int32_t m_nFXIndex;                       // +0x53c (schema: m_nFXIndex)
    CUtlVector<float> m_vec_speed;            // +0x540
    CUtlVector<int32_t> m_vec_width;          // +0x558
    CUtlVector<int32_t> m_vec_damage;         // +0x570
    CUtlVector<float> m_vec_silence_duration; // +0x588
    CUtlVector<float> m_vec_stun_duration;    // +0x5a0
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(offsetof(CDAC_Ability_Earth_Spirit_Geomagnetic_Grip, m_iProjectile) == 0x538, "Geomagnetic_Grip::m_iProjectile");
static_assert(offsetof(CDAC_Ability_Earth_Spirit_Geomagnetic_Grip, m_nFXIndex) == 0x53c, "Geomagnetic_Grip::m_nFXIndex");
static_assert(sizeof(CDAC_Ability_Earth_Spirit_Geomagnetic_Grip) == 0x5b8, "CDAC_Ability_Earth_Spirit_Geomagnetic_Grip size");
void CDAC_Ability_Earth_Spirit_Geomagnetic_Grip::Spawn(const CEntityKeyValues* pKV) {
    CDACAbilitySpawnBase::Spawn(pKV);
    LoadAbilitySpecial("speed", m_vec_speed);
    LoadAbilitySpecial("width", m_vec_width);
    LoadAbilitySpecial("damage", m_vec_damage);
    LoadAbilitySpecial("silence_duration", m_vec_silence_duration);
    LoadAbilitySpecial("stun_duration", m_vec_stun_duration);
}

class CDAC_Ability_VoidSpirit_Dissimilate : public DACSpawnG9::CDACAbilitySpawnBase {
public:
    CUtlVector<int32_t> m_vec_bonus_damage;           // +0x538
    CUtlVector<float> m_vec_disappear_duration;       // +0x550
    CUtlVector<int32_t> m_vec_damage_distance;        // +0x568
    CUtlVector<int32_t> m_vec_armor_reduction;        // +0x580
    CUtlVector<float> m_vec_armor_reduction_duration; // +0x598
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Ability_VoidSpirit_Dissimilate) == 0x5b0, "CDAC_Ability_VoidSpirit_Dissimilate size");
void CDAC_Ability_VoidSpirit_Dissimilate::Spawn(const CEntityKeyValues* pKV) {
    CDACAbilitySpawnBase::Spawn(pKV);
    LoadAbilitySpecial("bonus_damage", m_vec_bonus_damage);
    LoadAbilitySpecial("disappear_duration", m_vec_disappear_duration);
    LoadAbilitySpecial("damage_distance", m_vec_damage_distance);
    LoadAbilitySpecial("armor_reduction", m_vec_armor_reduction);
    LoadAbilitySpecial("armor_reduction_duration", m_vec_armor_reduction_duration);
}

class CDAC_Ability_Windrunner_Shackleshot : public DACSpawnG9::CDACAbilitySpawnBase {
public:
    CUtlVector<int32_t> m_vec_projectile_speed;          // +0x538
    CUtlVector<float> m_vec_stun_duration_success;       // +0x550
    CUtlVector<float> m_vec_stun_duration_failure;       // +0x568
    CUtlVector<int32_t> m_vec_shackle_cell_search_range; // +0x580
    CUtlVector<int32_t> m_vec_shackle_search_angle;      // +0x598
    Vector m_vArrowStartPos;                             // +0x5b0 (schema: m_vArrowStartPos)
    CBaseHandle m_hTarget;                               // +0x5bc (schema: m_hTarget)
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(offsetof(CDAC_Ability_Windrunner_Shackleshot, m_vArrowStartPos) == 0x5b0, "Shackleshot::m_vArrowStartPos");
static_assert(offsetof(CDAC_Ability_Windrunner_Shackleshot, m_hTarget) == 0x5bc, "Shackleshot::m_hTarget");
static_assert(sizeof(CDAC_Ability_Windrunner_Shackleshot) == 0x5c0, "CDAC_Ability_Windrunner_Shackleshot size");
void CDAC_Ability_Windrunner_Shackleshot::Spawn(const CEntityKeyValues* pKV) {
    CDACAbilitySpawnBase::Spawn(pKV);
    LoadAbilitySpecial("projectile_speed", m_vec_projectile_speed);
    LoadAbilitySpecial("stun_duration_success", m_vec_stun_duration_success);
    LoadAbilitySpecial("stun_duration_failure", m_vec_stun_duration_failure);
    LoadAbilitySpecial("shackle_cell_search_range", m_vec_shackle_cell_search_range);
    LoadAbilitySpecial("shackle_search_angle", m_vec_shackle_search_angle);
}

class CDAC_Ability_Rubick_FadeBolt : public DACSpawnG9::CDACAbilitySpawnBase {
public:
    CUtlVector<int32_t> m_vec_jump_range;           // +0x538
    CUtlVector<int32_t> m_vec_jumps;                // +0x550
    CUtlVector<float> m_vec_duration;               // +0x568
    CUtlVector<int32_t> m_vec_damage;               // +0x580
    CUtlVector<int32_t> m_vec_damage_reduction_pct; // +0x598
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Ability_Rubick_FadeBolt) == 0x5b0, "CDAC_Ability_Rubick_FadeBolt size");
void CDAC_Ability_Rubick_FadeBolt::Spawn(const CEntityKeyValues* pKV) {
    CDACAbilitySpawnBase::Spawn(pKV);
    LoadAbilitySpecial("jump_range", m_vec_jump_range);
    LoadAbilitySpecial("jumps", m_vec_jumps);
    LoadAbilitySpecial("duration", m_vec_duration);
    LoadAbilitySpecial("damage", m_vec_damage);
    LoadAbilitySpecial("damage_reduction_pct", m_vec_damage_reduction_pct);
}

// ---- 12 Global-Scope CDAC_Item_*::Spawn (10 x 638 B + 2 x 295 B, exact schema sizeof) ----

class CDAC_Item_RefresherOrbOLD : public DACSpawnG9::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vec_mana_restored;             // +0x578
    CUtlVector<int32_t> m_vec_refresh_radius;            // +0x590
    CUtlVector<int32_t> m_vec_ally_cooldown_multiplier;  // +0x5a8
    CUtlVector<int32_t> m_vec_ally_mana_restored;        // +0x5c0
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_RefresherOrbOLD) == 0x5d8, "CDAC_Item_RefresherOrbOLD size");
void CDAC_Item_RefresherOrbOLD::Spawn(const CEntityKeyValues* pKV) {
    CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("cooldown", m_vecCooldown);
    LoadAbilitySpecial("mana_restored", m_vec_mana_restored);
    LoadAbilitySpecial("refresh_radius", m_vec_refresh_radius);
    LoadAbilitySpecial("ally_cooldown_multiplier", m_vec_ally_cooldown_multiplier);
    LoadAbilitySpecial("ally_mana_restored", m_vec_ally_mana_restored);
}

class CDAC_Item_AssaultCuirass : public DACSpawnG9::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vec_attack_speed_buff;   // +0x578
    CUtlVector<int32_t> m_vec_armor_buff;          // +0x590
    CUtlVector<int32_t> m_vec_attack_speed_debuff; // +0x5a8
    CUtlVector<int32_t> m_vec_armor_debuff;        // +0x5c0
    CUtlVector<int32_t> m_vec_radius;              // +0x5d8
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_AssaultCuirass) == 0x5f0, "CDAC_Item_AssaultCuirass size");
void CDAC_Item_AssaultCuirass::Spawn(const CEntityKeyValues* pKV) {
    CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("attack_speed_buff", m_vec_attack_speed_buff);
    LoadAbilitySpecial("armor_buff", m_vec_armor_buff);
    LoadAbilitySpecial("attack_speed_debuff", m_vec_attack_speed_debuff);
    LoadAbilitySpecial("armor_debuff", m_vec_armor_debuff);
    LoadAbilitySpecial("radius", m_vec_radius);
}

class CDAC_Item_ArcaneBootsOld : public DACSpawnG9::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vec_replenish_radius;          // +0x578
    CUtlVector<int32_t> m_vec_replenish_amount;          // +0x590
    CUtlVector<int32_t> m_vec_mana_trigger_percentage;   // +0x5a8
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_ArcaneBootsOld) == 0x5c0, "CDAC_Item_ArcaneBootsOld size");
void CDAC_Item_ArcaneBootsOld::Spawn(const CEntityKeyValues* pKV) {
    CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("replenish_radius", m_vec_replenish_radius);
    LoadAbilitySpecial("replenish_amount", m_vec_replenish_amount);
    LoadAbilitySpecial("mana_trigger_percentage", m_vec_mana_trigger_percentage);
    LoadAbilitySpecial("cooldown", m_vecCooldown);
    LoadAbilitySpecial("manaCost", m_vecManaCost);
}

class CDAC_Item_SkadiOLD : public DACSpawnG9::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vec_health_bonus;         // +0x578
    CUtlVector<float> m_vec_cold_duration_melee;    // +0x590
    CUtlVector<float> m_vec_cold_duration_ranged;   // +0x5a8
    CUtlVector<int32_t> m_vec_cold_movement_speed;  // +0x5c0
    CUtlVector<int32_t> m_vec_cold_attack_speed;    // +0x5d8
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_SkadiOLD) == 0x5f0, "CDAC_Item_SkadiOLD size");
void CDAC_Item_SkadiOLD::Spawn(const CEntityKeyValues* pKV) {
    CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("health_bonus", m_vec_health_bonus);
    LoadAbilitySpecial("cold_duration_melee", m_vec_cold_duration_melee);
    LoadAbilitySpecial("cold_duration_ranged", m_vec_cold_duration_ranged);
    LoadAbilitySpecial("cold_movement_speed", m_vec_cold_movement_speed);
    LoadAbilitySpecial("cold_attack_speed", m_vec_cold_attack_speed);
}

class CDAC_Item_CraniumBasherOld : public DACSpawnG9::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vec_bash_chance;       // +0x578
    CUtlVector<float> m_vec_bash_duration;       // +0x590
    CUtlVector<int32_t> m_vec_attack_damage;     // +0x5a8
    CUtlVector<int32_t> m_vec_bonus_chance_damage;// +0x5c0
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_CraniumBasherOld) == 0x5d8, "CDAC_Item_CraniumBasherOld size");
void CDAC_Item_CraniumBasherOld::Spawn(const CEntityKeyValues* pKV) {
    CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("cooldown", m_vecCooldown);
    LoadAbilitySpecial("bash_chance", m_vec_bash_chance);
    LoadAbilitySpecial("bash_duration", m_vec_bash_duration);
    LoadAbilitySpecial("attack_damage", m_vec_attack_damage);
    LoadAbilitySpecial("bonus_chance_damage", m_vec_bonus_chance_damage);
}

class CDAC_Item_BloodthornOld : public DACSpawnG9::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vec_attack_damage;            // +0x578
    CUtlVector<int32_t> m_vec_mana_trigger_percentage;  // +0x590
    CUtlVector<float> m_vec_silence_duration;           // +0x5a8
    CUtlVector<int32_t> m_vec_target_crit_multiplier;   // +0x5c0
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_BloodthornOld) == 0x5d8, "CDAC_Item_BloodthornOld size");
void CDAC_Item_BloodthornOld::Spawn(const CEntityKeyValues* pKV) {
    CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("cooldown", m_vecCooldown);
    LoadAbilitySpecial("attack_damage", m_vec_attack_damage);
    LoadAbilitySpecial("mana_trigger_percentage", m_vec_mana_trigger_percentage);
    LoadAbilitySpecial("silence_duration", m_vec_silence_duration);
    LoadAbilitySpecial("target_crit_multiplier", m_vec_target_crit_multiplier);
}

class CDAC_Item_Crystalis : public DACSpawnG9::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vec_attack_damage;                     // +0x578
    CUtlVector<int32_t> m_vec_bonus_damage_chance;               // +0x590
    CUtlVector<int32_t> m_vec_bonus_damage_multiplier;           // +0x5a8
    CUtlVector<int32_t> m_vec_offensive_bonus_damage_multiplier; // +0x5c0
    CUtlVector<int32_t> m_vec_support_bonus_damage;              // +0x5d8
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_Crystalis) == 0x5f0, "CDAC_Item_Crystalis size");
void CDAC_Item_Crystalis::Spawn(const CEntityKeyValues* pKV) {
    CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("attack_damage", m_vec_attack_damage);
    LoadAbilitySpecial("bonus_damage_chance", m_vec_bonus_damage_chance);
    LoadAbilitySpecial("bonus_damage_multiplier", m_vec_bonus_damage_multiplier);
    LoadAbilitySpecial("offensive_bonus_damage_multiplier", m_vec_offensive_bonus_damage_multiplier);
    LoadAbilitySpecial("support_bonus_damage", m_vec_support_bonus_damage);
}

class CDAC_Item_GlovesOfHaste : public DACSpawnG9::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vec_attack_speed;                // +0x578
    CUtlVector<int32_t> m_vec_offensive_aspd;              // +0x590
    CUtlVector<int32_t> m_vec_support_mana_percent;        // +0x5a8
    CUtlVector<int32_t> m_vec_defensive_ministun_attacks;  // +0x5c0
    CUtlVector<float> m_vec_defensive_ministun_duration;   // +0x5d8
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_GlovesOfHaste) == 0x5f0, "CDAC_Item_GlovesOfHaste size");
void CDAC_Item_GlovesOfHaste::Spawn(const CEntityKeyValues* pKV) {
    CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("attack_speed", m_vec_attack_speed);
    LoadAbilitySpecial("offensive_aspd", m_vec_offensive_aspd);
    LoadAbilitySpecial("support_mana_percent", m_vec_support_mana_percent);
    LoadAbilitySpecial("defensive_ministun_attacks", m_vec_defensive_ministun_attacks);
    LoadAbilitySpecial("defensive_ministun_duration", m_vec_defensive_ministun_duration);
}

class CDAC_Item_MoonShard : public DACSpawnG9::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vec_attack_speed;                    // +0x578
    CUtlVector<int32_t> m_vec_offensive_attack_speed;          // +0x590
    CUtlVector<int32_t> m_vec_defensive_evade_frequency;       // +0x5a8
    CUtlVector<int32_t> m_vec_support_attack_speed;            // +0x5c0
    CUtlVector<int32_t> m_vec_support_attack_damage_reduction; // +0x5d8
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_MoonShard) == 0x5f0, "CDAC_Item_MoonShard size");
void CDAC_Item_MoonShard::Spawn(const CEntityKeyValues* pKV) {
    CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("attack_speed", m_vec_attack_speed);
    LoadAbilitySpecial("offensive_attack_speed", m_vec_offensive_attack_speed);
    LoadAbilitySpecial("defensive_evade_frequency", m_vec_defensive_evade_frequency);
    LoadAbilitySpecial("support_attack_speed", m_vec_support_attack_speed);
    LoadAbilitySpecial("support_attack_damage_reduction", m_vec_support_attack_damage_reduction);
}

class CDAC_Item_SilverEdge : public DACSpawnG9::CDACItemSpawnBase {
public:
    CUtlVector<float> m_vec_break_duration;    // +0x578
    CUtlVector<int32_t> m_vec_offensive_damage;// +0x590
    CUtlVector<int32_t> m_vec_attack_speed;    // +0x5a8
    CUtlVector<int32_t> m_vec_bonus_health;    // +0x5c0
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_SilverEdge) == 0x5d8, "CDAC_Item_SilverEdge size");
void CDAC_Item_SilverEdge::Spawn(const CEntityKeyValues* pKV) {
    CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("cooldown", m_vecCooldown);
    LoadAbilitySpecial("break_duration", m_vec_break_duration);
    LoadAbilitySpecial("offensive_damage", m_vec_offensive_damage);
    LoadAbilitySpecial("attack_speed", m_vec_attack_speed);
    LoadAbilitySpecial("bonus_health", m_vec_bonus_health);
}

class CDAC_Item_HypeBreaker : public DACSpawnG9::CDACItemSpawnBase {
public:
    CUtlVector<int32_t> m_vec_hype_burn; // +0x578
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_HypeBreaker) == 0x590, "CDAC_Item_HypeBreaker size");
void CDAC_Item_HypeBreaker::Spawn(const CEntityKeyValues* pKV) {
    CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("cooldown", m_vecCooldown);
    LoadAbilitySpecial("hype_burn", m_vec_hype_burn);
}

class CDAC_Item_HeavensHalberd : public DACSpawnG9::CDACItemSpawnBase {
public:
    CUtlVector<float> m_vec_disarm_duration; // +0x578
    void Spawn(const CEntityKeyValues* pKV) override;
};
static_assert(sizeof(CDAC_Item_HeavensHalberd) == 0x590, "CDAC_Item_HeavensHalberd size");
void CDAC_Item_HeavensHalberd::Spawn(const CEntityKeyValues* pKV) {
    CDACItemSpawnBase::Spawn(pKV);
    LoadAbilitySpecial("disarm_duration", m_vec_disarm_duration);
    LoadAbilitySpecial("cooldown", m_vecCooldown);
}
