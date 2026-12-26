#pragma once
// src: RTTI (CDAC_Modifier_PurePainExtraArmor, CDAC_Modifier_HuntingHat,
//            CDAC_Modifier_WildAlliance_Bonus, CDAC_Modifier_BigTimeContract,
//            CDAC_Modifier_ReplaceSynergy, CDAC_Modifier_Enigma_Primordial_Bonus,
//            CDAC_Modifier_Inventor_Delayed_Explosion, CDAC_Modifier_FacelessVoid_Chronocube,
//            CDAC_Modifier_Shaman_Hop in server.dll);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      imp (vstdlib.dll!RandomFloat);
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server DAC modifier lifecycle (OnCreated / OnDestroy / WriteTooltip) header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

extern "C" __declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal); // src: imp:vstdlib.dll!RandomFloat

// ---- KeyValues & modifier helpers ----
void* Server_KVAlloc(size_t nSize);                                                             // src: server.dll:0xbdfb60
KeyValues* Server_KVConstruct(void* pMem, const char* pszName);                                 // src: server.dll:0xbdfa00
void Server_KVCopySubkeys(KeyValues* pSrc, KeyValues* pDst);                                    // src: server.dll:0xbe0120
void Server_KVSetInt(KeyValues* pKV, const char* pszKey, int32_t nVal);                         // src: server.dll:0xbe8010
void Server_KVSetFloat(KeyValues* pKV, const char* pszKey, float flVal);                        // src: server.dll:0xbe7f40
void Server_UtlStringSet(CUtlString* pStr, const char* pszVal);                                 // src: server.dll:0xbdc7b0
void Server_WolfLeapOnCreated(CDAC_Modifier* pSelf, KeyValues* pKV);                            // src: server.dll:0x0d0750
CDAC_NPC* Server_ModifierGetCasterHelper(CDAC_Modifier* pSelf);                                 // src: server.dll:0x0f2940
void Server_UnitRemoveModifierByName(CDAC_NPC* pUnit, const char* pszName, CDAC_NPC* pCaster);  // src: server.dll:0x2b3260

// ---- 1. CDAC_Modifier_PurePainExtraArmorOps ----
class CDAC_Modifier_PurePainExtraArmorOps : public CDAC_Modifier {
public:
    uint32_t m_hTarget;    // +0x840
    int32_t m_nExtraArmor; // +0x844

    void OnCreated(KeyValues* pKV); // server.dll:0x35bcf0 (252 B)
};
static_assert(offsetof(CDAC_Modifier_PurePainExtraArmorOps, m_nExtraArmor) == 0x844, "m_nExtraArmor");

// ---- 2. CDAC_Modifier_HuntingHatOps ----
class CDAC_Modifier_HuntingHatOps : public CDAC_Modifier {
public:
    int32_t m_nSynergyPriority; // +0x840
    int32_t m_nSynergyKeyword;  // +0x844
    int32_t m_nAttackSpeed;     // +0x848
    int32_t m_nGold;            // +0x84c
    int32_t m_nPercentGold;     // +0x850

    void OnCreated(KeyValues* pKV); // server.dll:0x2715c0 (171 B)
};
static_assert(offsetof(CDAC_Modifier_HuntingHatOps, m_nPercentGold) == 0x850, "m_nPercentGold");

// ---- 3. CDAC_Modifier_WildAlliance_BonusOps ----
class CDAC_Modifier_WildAlliance_BonusOps : public CDAC_Modifier {
public:
    KeyValues* m_pCachedKV;  // +0x840
    CUtlString m_strModName; // +0x848

    void OnCreated(KeyValues* pKV); // server.dll:0x311170 (154 B)
};
static_assert(offsetof(CDAC_Modifier_WildAlliance_BonusOps, m_strModName) == 0x848, "m_strModName");

// ---- 4. CDAC_Modifier_BigTimeContractOps ----
class CDAC_Modifier_BigTimeContractOps : public CDAC_Modifier {
public:
    int32_t m_nDefensiveHealthBonus; // +0x840
    int32_t m_nOffensiveDamage;      // +0x844
    int32_t m_nSynergyPriority;      // +0x848
    int32_t m_nSynergyKeyword;       // +0x84c

    void OnCreated(KeyValues* pKV); // server.dll:0x22a100 (147 B)
};
static_assert(offsetof(CDAC_Modifier_BigTimeContractOps, m_nSynergyKeyword) == 0x84c, "m_nSynergyKeyword");

// ---- 5. CDAC_Modifier_ReplaceSynergyOps ----
class CDAC_Modifier_ReplaceSynergyOps : public CDAC_Modifier {
public:
    int32_t m_nSynergyPriority; // +0x840
    int32_t m_nKeywordToAdd;    // +0x844
    int32_t m_nKeywordToRemove; // +0x848

    void OnCreated(KeyValues* pKV); // server.dll:0x24f2b0 (147 B)
};
static_assert(offsetof(CDAC_Modifier_ReplaceSynergyOps, m_nKeywordToRemove) == 0x848, "m_nKeywordToRemove");

// ---- 6. CDAC_Modifier_Enigma_Primordial_BonusOps ----
class CDAC_Modifier_Enigma_Primordial_BonusOps : public CDAC_Modifier {
public:
    int32_t m_nPrimordialKeyword; // +0x840 (0x21 in OnCreated 0x14b480)
    bool m_bPrimordialActive;     // +0x844 (true in OnCreated 0x14b480)
    int32_t m_nMaleficeKeyword;   // +0x848 (0x21 in OnCreated 0x14b480)
    int32_t m_nBonusRank;         // +0x84c
    int32_t m_nPulseCount;        // +0x850
    float m_flNextPulseTime;      // +0x854
    int32_t m_nDamage;            // +0x858
    float m_flMaleficeDuration;   // +0x85c
    float m_flTickRate;           // +0x860
    float m_flStunDuration;       // +0x864

    void WriteTooltip(KeyValues* pKV, int32_t nStacks); // server.dll:0x14b530 (138 B)
};
static_assert(offsetof(CDAC_Modifier_Enigma_Primordial_BonusOps, m_flStunDuration) == 0x864, "m_flStunDuration");

// ---- 7. CDAC_Modifier_Inventor_Delayed_ExplosionOps ----
class CDAC_Modifier_Inventor_Delayed_ExplosionOps : public CDAC_Modifier {
public:
    int32_t m_nDamageHpPct; // +0x840
    float m_flMinDelay;     // +0x844
    float m_flMaxDelay;     // +0x848

    void OnCreated(KeyValues* pKV); // server.dll:0x33e380 (138 B)
};
static_assert(offsetof(CDAC_Modifier_Inventor_Delayed_ExplosionOps, m_flMaxDelay) == 0x848, "m_flMaxDelay");

// ---- 8. CDAC_Modifier_FacelessVoid_ChronocubeOps ----
class CDAC_Modifier_FacelessVoid_ChronocubeOps : public CDAC_Modifier {
public:
    Vector m_vCenter;                  // +0x840
    float m_flRadius;                  // +0x84c
    uint64_t m_nCubeMeta;              // +0x850
    CUtlVector<CDAC_NPC*> m_vecFrozen; // +0x858

    void OnDestroy(); // server.dll:0x13c3f0 (135 B)
};
static_assert(offsetof(CDAC_Modifier_FacelessVoid_ChronocubeOps, m_vecFrozen) == 0x858, "m_vecFrozen");

// ---- 9. CDAC_Modifier_Shaman_HopOps ----
class CDAC_Modifier_Shaman_HopOps : public CDAC_Modifier {
public:
    float m_flJumpHeight;       // +0x840
    float m_flStartY;           // +0x844
    float m_flStartZ;           // +0x848
    Vector m_vTargetPos;        // +0x84c
    Vector m_vVelocity;         // +0x858
    float m_flHorizontalSpeed;  // +0x864
    float m_flLeapDistance;     // +0x868
    float m_flElapsedTime;      // +0x86c
    float m_flTotalDuration;    // +0x870
    float m_flPeakHeight;       // +0x874
    bool m_bLeapActive;         // +0x878
    bool m_bClampToBoard;       // +0x879
    int32_t m_nHopFlags;        // +0x87c
    int32_t m_nHops;            // +0x880

    void OnCreated(KeyValues* pKV); // server.dll:0x2432a0 (66 B)
};
static_assert(offsetof(CDAC_Modifier_Shaman_HopOps, m_nHops) == 0x880, "m_nHops");
