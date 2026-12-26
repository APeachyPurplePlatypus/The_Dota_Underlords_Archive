// src: RTTI (.?AVCDAC_Modifier_HornOfTheAlpha@@ in server.dll:0x2706d0, 338 B)
//      str "summon_unit_id", "summon_range", "summon_cooldown", "summon_duration",
//      "bonus_attack_count", "bonus_max_hp"
//      server.dll:0xbe0a50 (KeyValues::GetInt), server.dll:0xbe0910 (KeyValues::GetFloat)
//      server.dll:0x12b5fc0 (g_pDACGameRulesGM), server.dll:0x1253d90 (g_pDACGameConfigGM)

#include "include/dac_modifier_events.h"

class KeyValues {
public:
    float GetFloat(const char* pKeyName, float flDefault); // src: server.dll:0xbe0910
    int GetInt(const char* pKeyName, int nDefault);        // src: server.dll:0xbe0a50
};

struct DACUnitDefFlagView {
    uint8_t m_aPrefix[0x207]; // +0x00..+0x207 // RULE-EXCEPTION: filler-member, opaque DACUnitDef prefix before flag (+0x207)
    bool m_bCanSummonFromItem;// +0x207 (guess name)
};

class IDACGameConfigUnitLookup {
public:
    virtual ~IDACGameConfigUnitLookup() = 0;
    virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0;
    virtual void Slot7() = 0; virtual void Slot8() = 0; virtual void Slot9() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual const DACUnitDefFlagView* FindUnitDefinition(int32_t nUnitID) = 0; // slot 12 (+0x60)
};
extern IDACGameConfigUnitLookup* g_pDACGameConfigGM; // src: server.dll:0x1253d90
extern void* g_pDACGameRulesGM;                      // src: server.dll:0x12b5fc0

class CDAC_Modifier_HornOfTheAlpha : public CDAC_Modifier {
public:
    virtual void OnCreated(KeyValues* pKV); // src: server.dll:0x2706d0 (slot 68)

    int32_t m_nSummonUnitId;     // +0x840 str "summon_unit_id"
    int32_t m_nSummonRange;      // +0x844 str "summon_range"
    float m_flSummonCooldown;    // +0x848 str "summon_cooldown"
    float m_flSummonDuration;    // +0x84c str "summon_duration"
    int32_t m_nBonusAttackCount; // +0x850 str "bonus_attack_count"
    int32_t m_nBonusMaxHp;       // +0x854 str "bonus_max_hp"
    int32_t m_nSummonState;      // +0x858 (guess name: -1 on create)
};
static_assert(offsetof(CDAC_Modifier_HornOfTheAlpha, m_nSummonUnitId) == 0x840, "m_nSummonUnitId");
static_assert(offsetof(CDAC_Modifier_HornOfTheAlpha, m_nSummonState) == 0x858, "m_nSummonState");

// server.dll:0x2706d0 (338 B)
void CDAC_Modifier_HornOfTheAlpha::OnCreated(KeyValues* pKV) {
    m_nSummonUnitId = pKV->GetInt("summon_unit_id", 0);
    m_nSummonRange = pKV->GetInt("summon_range", 0);
    m_flSummonCooldown = pKV->GetFloat("summon_cooldown", 0.0f);
    m_flSummonDuration = pKV->GetFloat("summon_duration", 0.0f);
    m_nBonusAttackCount = pKV->GetInt("bonus_attack_count", 0);
    m_nBonusMaxHp = pKV->GetInt("bonus_max_hp", 0);
    m_nSummonState = -1;
    CDAC_NPC* pParent = GetModifierParent(this);
    if (g_pDACGameRulesGM) {
        const DACUnitDefFlagView* pDef = g_pDACGameConfigGM->FindUnitDefinition(pParent->m_nUnitID);
        if (pDef && pDef->m_bCanSummonFromItem) {
            m_flThinkInterval = m_flSummonCooldown;
            m_flThinkTimeAccumulator = 0.0f;
        }
    }
}
