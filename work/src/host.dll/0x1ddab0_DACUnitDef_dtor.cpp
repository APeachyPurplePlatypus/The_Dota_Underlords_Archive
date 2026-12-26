// src: RTTI .?AUDACUnitDef@@ (host.dll:0x1ddab0, 2646 B, base IDACGameDefinition vtable 0x33d250)
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

class IDACGameDefinition {
public:
    virtual ~IDACGameDefinition() {}
};

// Complete layout of DACUnitDef matching host.dll:0x1ddab0 (~DACUnitDef).
// Fields +0x008..+0x27a match work/include/source2/dac_definitions.h; +0x1a0..+0x1e8
// have trivial element destruction in the binary (CUtlVector<const char*>).
struct DACUnitDef : public IDACGameDefinition {
    int32_t m_nID;                               // +0x008
    CUtlString m_strName;                        // +0x010
    int32_t m_nDraftTier;                        // +0x018
    int32_t m_nGoldCost;                         // +0x01c
    CUtlString m_strDisplayName;                 // +0x020
    CUtlString m_strDotaUnitName;                // +0x028
    CUtlString m_strTextureName;                 // +0x030
    CUtlVector<CUtlString> m_vecModel;           // +0x038
    CUtlString m_strProjectileModel;             // +0x050
    int32_t m_nProjectileSpeed;                  // +0x058
    CUtlString m_strSoundSet;                    // +0x060
    CUtlVector<float> m_vecModelScale;           // +0x068
    float m_flModelScaleRandom;                  // +0x080
    bool m_bScaleOnlyBaseModel;                  // +0x084
    CUtlVectorFixed<int32_t, 4> m_vecKeywords;   // +0x088
    int32_t m_nBonusKeyword;                     // +0x09c
    CUtlVector<int32_t> m_vecHealth;             // +0x0a0
    CUtlVector<int32_t> m_vecHealthRegen;        // +0x0b8
    CUtlVector<int32_t> m_vecArmor;              // +0x0d0
    CUtlVector<int32_t> m_vecMagicResist;        // +0x0e8
    CUtlVector<int32_t> m_vecDamageMin;          // +0x100
    CUtlVector<int32_t> m_vecDamageMax;          // +0x118
    CUtlVector<float> m_vecManaRegen;            // +0x130
    int32_t m_nAttackRange;                      // +0x148
    int32_t m_nMoveSpeed;                        // +0x14c
    CUtlVector<float> m_vecAttackRate;           // +0x150
    CUtlVector<float> m_vecAttackAnimationPoint; // +0x168
    CUtlVector<int32_t> m_vecMaxMana;            // +0x180
    int32_t m_nPowerLevel;                       // +0x198
    CUtlVector<const char*> m_vecAbilities;      // +0x1a0
    CUtlVector<const char*> m_vecExtraAbilities; // +0x1b8
    CUtlVector<const char*> m_vecPrecache;       // +0x1d0
    CUtlVector<const char*> m_vecHintWords;      // +0x1e8
    bool m_bDisableMovement;                     // +0x200
    bool m_bDisableAttack;                       // +0x201
    bool m_bDisableItems;                        // +0x202
    bool m_bNeutralCreep;                        // +0x203
    bool m_bIgnoreForRoundEnd;                   // +0x204
    bool m_bIsBarricade;                         // +0x205
    bool m_bIsPlaceable;                         // +0x206
    bool m_bIsUnderlord;                         // +0x207
    bool m_bIncreasesKillCounts;                 // +0x208
    bool m_bDisableOutline;                      // +0x209
    bool m_bUseConstantAnimationLayer;           // +0x20a
    CUtlVector<int32_t> m_vecPreventManaItems;   // +0x210
    CUtlVector<int32_t> m_vecHealthBarOffset;    // +0x228
    bool m_bIgnoreMoveSpeedLimit;                // +0x240
    int32_t m_nGlobalMeterEntity;                // +0x244
    CUtlString m_strAssassinModifier;            // +0x248
    CUtlString m_strBaseClass;                   // +0x250
    CUtlString m_strDeathModifier;               // +0x258
    CUtlString m_strDeathEffect;                 // +0x260
    CUtlString m_strAmbientEffect;               // +0x268
    int32_t m_nUnitCapCost;                      // +0x270
    int32_t m_nPlayerDamageOverride;             // +0x274
    bool m_bAIPassiveAbility;                    // +0x278
    bool m_bAIIsMelee;                           // +0x279
    bool m_bAIAura;                              // +0x27a
    CUtlVector<int32_t> m_vecHypeBarColors0;     // +0x280
    CUtlVector<int32_t> m_vecHypeBarColors1;     // +0x298
    CUtlVector<int32_t> m_vecHypeBarColors2;     // +0x2b0
    int64_t m_nTailData0;                        // +0x2c8
    int64_t m_nTailData1;                        // +0x2d0
    int64_t m_nTailData2;                        // +0x2d8
    CUtlString m_strTail0;                       // +0x2e0
    CUtlString m_strTail1;                       // +0x2e8
    int64_t m_nTailData3;                        // +0x2f0

};

DACUnitDef* CreateUnitDef() {
    return new DACUnitDef();
}

static_assert(sizeof(DACUnitDef) == 0x2f8, "DACUnitDef size");
static_assert(offsetof(DACUnitDef, m_vecModel) == 0x38, "m_vecModel");
static_assert(offsetof(DACUnitDef, m_vecModelScale) == 0x68, "m_vecModelScale");
static_assert(offsetof(DACUnitDef, m_vecKeywords) == 0x88, "m_vecKeywords");
static_assert(offsetof(DACUnitDef, m_vecAbilities) == 0x1a0, "m_vecAbilities");
static_assert(offsetof(DACUnitDef, m_vecHealthBarOffset) == 0x228, "m_vecHealthBarOffset");
static_assert(offsetof(DACUnitDef, m_strAssassinModifier) == 0x248, "m_strAssassinModifier");
static_assert(offsetof(DACUnitDef, m_vecHypeBarColors0) == 0x280, "m_vecHypeBarColors0");
static_assert(offsetof(DACUnitDef, m_vecHypeBarColors2) == 0x2b0, "m_vecHypeBarColors2");
static_assert(offsetof(DACUnitDef, m_strTail0) == 0x2e0, "m_strTail0");
static_assert(offsetof(DACUnitDef, m_strTail1) == 0x2e8, "m_strTail1");
