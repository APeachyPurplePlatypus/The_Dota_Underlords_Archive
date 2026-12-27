#pragma once
// src: schema (work/schemas/server.dll.json: CDAC_Ability 0x538, CDAC_Ability_Underlord 0x538,
//      CDAC_Ability_Hobgen_Explosivo 0x590, CDAC_Ability_KeeperOfTheLight_Illuminate 0x5d0,
//      CDAC_Ability_Windrunner_Powershot 0x5f0);
//      RTTI (.?AUDAC_AbilityData_t@@, .?AVCDAC_Ability_Underlord@@, .?AVCDAC_Ability_Hobgen_Explosivo@@,
//      .?AVCDAC_Ability_KeeperOfTheLight_Illuminate@@, .?AVCDAC_Ability_Windrunner_Powershot@@)
// Standalone Source 2 server DAC hero & underlord ability layouts (reads server_entities.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "server_entities.h"
#include "dac_ability_data.h"
#include "server_dac_particlemgr.h"
#include "dac_shareddefs.h"

class ISchemaSystemTypeScope;

inline void CDAC_IntrinsicBuffRef::Link(CDAC_IntrinsicBuffList* pList)
{
    m_pList = pList;
    if (pList) {
        m_pNext = pList->m_pHead;
        if (pList->m_pHead)
            pList->m_pHead->m_pPrev = this;
        m_pPrev = nullptr;
        pList->m_pHead = this;
    }
}

inline void CDAC_IntrinsicBuffRef::Set(CDAC_Modifier* pModifier)
{
    auto* pList = reinterpret_cast<CDAC_IntrinsicBuffList*>(pModifier);
    if (m_pList == pList)
        return;
    Unlink();
    Link(pList);
}

inline CDAC_IntrinsicBuffRef& CDAC_Ability::IntrinsicBuffRef()
{
    return m_IntrinsicBuff;
}

// The ability id returned by value (hidden result pointer, server.dll:0x0b4e20) is the schema atomic DACAbilityID_t
// (dac_shareddefs.h; RTTI .?AVDACAbilityID_t@@ in server.dll; mac552 __PRETTY_FUNCTION__ "static CDAC_Item
// *CDAC_Item::CreateItem(int, DACAbilityID_t, const char *)"). It replaces the former guessed wrapper CDAC_AbilityID.

// ---- DAC server game rules view ----
struct CDACGameRulesAbilityView {
    uint64_t m_aRuleFields[0xb40 / 8];
    int32_t m_nCombatStartTick; // +0xb40
};
static_assert(offsetof(CDACGameRulesAbilityView, m_nCombatStartTick) == 0xb40, "m_nCombatStartTick");
extern CDACGameRulesAbilityView* g_pDACGameRulesAbilities; // src: server.dll:0x12b5fc0

extern Vector g_vecInvalidPosition; // src: server.dll:0x1134bf0 (FLT_MAX, FLT_MAX, FLT_MAX)

// ---- Shared server ability helper functions ----
void DAC_Ability_DestroyModifier(IDACIntrinsicModifier* pMod, bool bImmediate);                                          // src: server.dll:0x2a2d00
void DAC_Ability_ThinkCallback();                                                                                        // src: server.dll:0x2098dc
bool DAC_Vector_IsNotEqual(const Vector& a, const Vector& b);                                                            // src: server.dll:0x0b4970
bool DAC_Ability_CanCastCommon(CDAC_Ability* pAbility);                                                                  // src: server.dll:0x0ce2e0
void DAC_BaseEntity_UpdateOnRemove(CBaseEntity* pEnt);                                                                   // src: server.dll:0x7d5ab0
void DAC_BaseEntity_SetThink(CBaseEntity* pEnt, void (*pfnThink)(), float flNextThink, uint32_t nContextHash, void* pCtx); // src: server.dll:0x3a5850

// CDAC_Ability virtual slots 210..270 are declared on the class itself (server_entities.h).

inline void (*DAC_Ability_GetResetCallback(const CDAC_Ability* pAbility))() {
    void (*pfn)() = nullptr;
    memcpy(&pfn, &pAbility->m_pfnThink, sizeof(pfn));
    return pfn;
}

// ---- CDAC_Ability_Underlord (schema server.dll.json: sizeof 0x538, base CDAC_Ability) ----
class CDAC_Ability_Underlord : public CDAC_Ability {
public:
    DAC_AbilityData_t* GetAbilityDataPtr() const {
        return m_pAbilityData;
    }
    int32_t GetOverrideManaCostValue() const {
        int32_t nVal = 0;
        nVal = m_nOverrideManaCost;
        return nVal;
    }
    void LoadAbilityData(bool bForce);                           // src: server.dll:0x0c98c0

    DACAbilityID_t GetAbilityID() override;                      // slot 211, server.dll:0x0b4e20 (61 B)
    int GetAbilityDamage() override;                             // slot 251, server.dll:0x0ccab0 (116 B)
    int GetAbilityManaCost(int nLevel) override;                 // slot 250, server.dll:0x0cca30 (120 B)
    float GetAbilityCooldown(int nLevel) override;               // slot 227, server.dll:0x0cd8d0 (121 B)
    int GetAbilityCastRange(const Vector& vecLocation, CBaseEntity* pTarget) override; // slot 215, server.dll:0x0c9ed0 (123 B)
    float GetAbilityDuration() override;                         // slot 216, server.dll:0x0cd840 (134 B)
    void UpdateOnRemove();                                       // server.dll:0x0c9830 (143 B)
    void ActivateAbility();                                      // server.dll:0x0ce510 (155 B)
    float GetAbilityCastPoint() override;                        // slot 233, server.dll:0x0c9f50 (168 B)
};
static_assert(sizeof(CDAC_Ability_Underlord) == 0x538, "CDAC_Ability_Underlord size");

// ---- CDAC_Ability_Hobgen_Explosivo (schema server.dll.json: sizeof 0x590, 2 fields) ----
class CDAC_Ability_Hobgen_Explosivo : public CDAC_Ability_Underlord {
public:
    void ActivateAbility();                                     // server.dll:0x38adf0
    void RefreshCastTarget();                                   // src: guess - server.dll:0x38ad10 updates m_hCastTarget
    bool HasValidTarget();                                       // server.dll:0x0ea3d0 (24 B, exact-refs)

    void OnChannelFinish(float flChannelTime) override;          // slot 244, server.dll:0x38b180

    uint8_t m_hCurrentProjectile[80]; // +0x538
    ParticleIndex_t m_nFXIndex;       // +0x588
    int32_t m_nFXReserved;            // +0x58c
};
static_assert(offsetof(CDAC_Ability_Hobgen_Explosivo, m_nFXIndex) == 0x588, "Hobgen_Explosivo::m_nFXIndex");
static_assert(sizeof(CDAC_Ability_Hobgen_Explosivo) == 0x590, "CDAC_Ability_Hobgen_Explosivo size");

// ---- CDAC_Ability_KeeperOfTheLight_Illuminate (schema server.dll.json: sizeof 0x5d0, 6 fields, base CDAC_Ability) ----
class CDAC_Ability_KeeperOfTheLight_Illuminate : public CDAC_Ability {
public:
    bool HasValidCastPosition() override;                        // slot 221, server.dll:0x0f0790 (50 B)

    uint64_t m_aIlluminateSpecials[0x18 / 8];              // +0x538..+0x550
    CDAC_AbilityLevelArray<float> m_vecMaxChannelTime;     // +0x550..+0x568
    uint64_t m_aIlluminateExtra[0x48 / 8];                 // +0x568..+0x5b0
    float m_fPower;                                        // +0x5b0
    int32_t m_iProjectile;                                 // +0x5b4
    int32_t m_nFXIndex;                                    // +0x5b8
    int32_t m_nFXIndexB;                                   // +0x5bc
    Vector m_vPos;                                         // +0x5c0
    float damage_per_second;                               // +0x5cc
};
static_assert(offsetof(CDAC_Ability_KeeperOfTheLight_Illuminate, m_fPower) == 0x5b0, "Illuminate::m_fPower");
static_assert(sizeof(CDAC_Ability_KeeperOfTheLight_Illuminate) == 0x5d0, "CDAC_Ability_KeeperOfTheLight_Illuminate size");

// ---- CDAC_Ability_Windrunner_Powershot (schema server.dll.json: sizeof 0x5f0, 4 fields, base CDAC_Ability) ----
class CDAC_Ability_Windrunner_Powershot : public CDAC_Ability {
public:
    CDAC_Ability_Windrunner_Powershot(); // called by ops 2 and 4 of the schema class ops server.dll:0x1864c0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    void OnChannelFinish(float flChannelTime) override;          // slot 244, server.dll:0x122e70 (209 B)

    int32_t m_iProjectile;                   // +0x538
    int32_t m_nFXIndex;                      // +0x53c
    float m_flPower;                         // +0x540
    float m_flChannelingPower;               // +0x544
    uint64_t m_aPowershotSpecials[0xa8 / 8]; // +0x548..+0x5f0
};
static_assert(offsetof(CDAC_Ability_Windrunner_Powershot, m_flChannelingPower) == 0x544, "Powershot::m_flChannelingPower");
static_assert(sizeof(CDAC_Ability_Windrunner_Powershot) == 0x5f0, "CDAC_Ability_Windrunner_Powershot size");
