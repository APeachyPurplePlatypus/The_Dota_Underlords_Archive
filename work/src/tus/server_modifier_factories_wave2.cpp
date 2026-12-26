// src: RTTI .?AV?$CModifierFactory@VCDAC_Modifier_...@@@@ in server.dll
//      (0x1e39a0 CDAC_Modifier, 0x1e3c40 TrollBonusBash, 0x268de0 MaelstromOld,
//       0x27ec90 NecronomiconSummon, 0x27fb20 Maelstrom_Rot1, 0x27fe50 Maelstrom,
//       0x2d4700 GlobalUnitChanges, 0x363e80 DemonSummon, 0x371ae0 DeathProphet_Exorcism,
//       0x376750 Synergy_Void; all verified byte-identical on canonical game recipe
//       MSVC 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast).

#define GAME_DLL
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_timers.h"
#include "../../include/source2/tier0_memalloc_iface.h"
#include "../../include/source2/tier1_containers.h"

inline void* operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}
inline void operator delete(void*) noexcept {}

class CDAC_Modifier;

class IModifierFactory {
public:
    virtual ~IModifierFactory() {}
    virtual CDAC_Modifier* CreateNewModifier() = 0;
    virtual bool IsModifier(CDAC_Modifier* pModifier) = 0;
};

// src: work/include/source2/dac_modifier.h (CDACModifierParticle, sizeof 0x0c)
struct CDACModifierParticleEntry {
    int32_t m_nParticleIndex;
    int32_t m_nPriority;
    bool m_bDestroyImmediately;
    bool m_bStatusEffect;
    bool m_bHeroEffect;
    bool m_bOverheadEffect;
};

struct CModifierLinkState {
    uint64_t m_nValue;
    CModifierLinkState() : m_nValue(0) {}
};

struct CModifierStringToken {
    uint32_t m_nHashCode;
    CModifierStringToken() : m_nHashCode(0) {}
};

struct CModifierEntityHandle {
    static constexpr uint32_t INVALID_EHANDLE_INDEX = 0xFFFFFFFFu;
    uint32_t m_Index;
    CModifierEntityHandle() = default;
    CModifierEntityHandle(uint32_t nIndex) : m_Index(nIndex) {}
    CModifierEntityHandle& operator=(uint32_t nIndex) {
        m_Index = nIndex;
        return *this;
    }
};

// src: work/include/source2/dac_modifier.h (schema sizeof 0x840, constructor verified against
//      server.dll:0x1e39a0, 0x1e3c40, 0x268de0, 0x27ec90, 0x27fb20, 0x27fe50, 0x2d4700, 0x363e80,
//      0x371ae0, 0x376750).
class CDAC_Modifier {
public:
    virtual ~CDAC_Modifier() {}

    CModifierLinkState m_nLinkState;                          // +0x008
    IModifierFactory* m_pFactory;                             // +0x010
    void* m_pManager;                                         // +0x018
    CUtlSymbolLarge m_class;                                  // +0x020
    CModifierStringToken m_classToken;                        // +0x028
    CUtlSymbolLarge m_szModifierAura;                         // +0x030
    uint64_t m_nAuraRefreshMask;                              // +0x038
    int32_t m_iIndex;                                         // +0x040
    float m_flCreationTime;                                   // +0x044
    int32_t m_iCreationFrame;                                 // +0x048
    float m_flLastAppliedTime;                                // +0x04c
    float m_flDuration;                                       // +0x050
    float m_flDieTime;                                        // +0x054
    CModifierEntityHandle m_hCaster;                          // +0x058
    CModifierEntityHandle m_hAbility;                         // +0x05c
    CModifierEntityHandle m_hParent;                          // +0x060
    CModifierEntityHandle m_hAuraOwner;                       // +0x064
    int32_t m_iStackCount;                                    // +0x068
    int16_t m_iAuraSearchTeam;                                // +0x06c
    int16_t m_iAuraSearchType;                                // +0x06e
    int32_t m_iAuraSearchFlags;                               // +0x070
    int32_t m_iAuraRadius;                                    // +0x074
    int32_t m_iTeam;                                          // +0x078
    int32_t m_iAttributes;                                    // +0x07c
    int32_t m_iSynergyLevel;                                  // +0x080
    int32_t m_iSynergyKeyword;                                // +0x084
    int16_t m_iPaddingToMakeSchemaHappy2;                     // +0x088
    bool m_bIsAura : 1;                                       // +0x08a bit 0
    bool m_bIsAuraActiveOnDeath : 1;                          // +0x08a bit 1
    bool m_bMarkedForDeletion : 1;                            // +0x08a bit 2
    bool m_bAuraIsHeal : 1;                                   // +0x08a bit 3
    bool m_bProvidedByAura : 1;                               // +0x08a bit 4
    bool m_bPurgedDestroy;                                    // +0x08b
    float m_flPreviousTick;                                   // +0x08c
    float m_flThinkInterval;                                  // +0x090
    float m_flThinkTimeAccumulator;                           // +0x094
    CUtlVector<CDACModifierParticleEntry> m_iParticles;       // +0x098
    CUtlVector<int32_t> m_vecPendingParticles;                // +0x0b0
    void* m_ModifierFunctions[239];                           // +0x0c8

    CDAC_Modifier()
        : m_hCaster(CModifierEntityHandle::INVALID_EHANDLE_INDEX)
        , m_hParent(CModifierEntityHandle::INVALID_EHANDLE_INDEX)
        , m_hAuraOwner(CModifierEntityHandle::INVALID_EHANDLE_INDEX)
    {
        m_bMarkedForDeletion = false;
        m_pFactory = nullptr;
        m_nAuraRefreshMask = 0x33333;
        m_iStackCount = 0;
        memset(m_ModifierFunctions, 0, sizeof(m_ModifierFunctions));
        m_iAttributes = 0;
        m_iSynergyLevel = 0;
        m_hAbility = CModifierEntityHandle(CModifierEntityHandle::INVALID_EHANDLE_INDEX);
        m_bPurgedDestroy = false;
    }
};
static_assert(sizeof(CDAC_Modifier) == 0x840, "CDAC_Modifier size");

// src: RTTI .?AVCDAC_Modifier_TrollBonusBash@@ (server.dll:0x1e3c40, 326 B, 3ch, sizeof 0x858;
//      fields from OnCreated server.dll:0x14d980: "bash_percent", "bash_duration")
class CDAC_Modifier_TrollBonusBash : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_TrollBonusBash() {}
    int32_t m_nBashPercent;  // +0x840 ("bash_percent")
    float m_flBashDuration;  // +0x844 ("bash_duration")
    CountdownTimer m_Timer;  // +0x848
};
static_assert(sizeof(CDAC_Modifier_TrollBonusBash) == 0x858, "CDAC_Modifier_TrollBonusBash size");

// src: RTTI .?AVCDAC_Modifier_MaelstromOld@@ (server.dll:0x268de0, 326 B, 3ch, sizeof 0x868;
//      fields from OnCreated server.dll:0x23a0e0)
class CDAC_Modifier_MaelstromOld : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_MaelstromOld() {}
    int32_t m_nBoltChancePercentage; // +0x840 ("bolt_chance_percentage")
    int32_t m_nBoltDamage;           // +0x844 ("bolt_damage")
    int32_t m_nBoltTargets;          // +0x848 ("bolt_targets")
    int32_t m_nBoltSearchRadius;     // +0x84c ("bolt_search_radius")
    float m_flChainDelayTime;        // +0x850 ("chain_delay_time")
    float m_flChainCooldown;         // +0x854 ("chain_cooldown")
    CountdownTimer m_CooldownTimer;  // +0x858
};
static_assert(sizeof(CDAC_Modifier_MaelstromOld) == 0x868, "CDAC_Modifier_MaelstromOld size");

// src: RTTI .?AVCDAC_Modifier_NecronomiconSummon@@ (server.dll:0x27ec90, 326 B, 3ch, sizeof 0x858)
class CDAC_Modifier_NecronomiconSummon : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_NecronomiconSummon() {}
    CountdownTimer m_SummonTimer; // +0x840
    int32_t m_nSummonCount;       // +0x850 guess: uninitialized derived fields
    float m_flSummonInterval;     // +0x854
};
static_assert(sizeof(CDAC_Modifier_NecronomiconSummon) == 0x858, "CDAC_Modifier_NecronomiconSummon size");

// src: RTTI .?AVCDAC_Modifier_DemonSummon@@ (server.dll:0x363e80, 326 B, 3ch, sizeof 0x858)
class CDAC_Modifier_DemonSummon : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_DemonSummon() {}
    CountdownTimer m_SummonTimer; // +0x840
    int32_t m_nSummonCount;       // +0x850 guess: uninitialized derived fields
    float m_flSummonInterval;     // +0x854
};
static_assert(sizeof(CDAC_Modifier_DemonSummon) == 0x858, "CDAC_Modifier_DemonSummon size");

// src: RTTI .?AVCDAC_Modifier_Maelstrom_Rot1@@ (server.dll:0x27fb20, 326 B, 3ch, sizeof 0x870;
//      fields from OnCreated server.dll:0x274390)
class CDAC_Modifier_Maelstrom_Rot1 : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_Maelstrom_Rot1() {}
    int32_t m_nBoltChancePercentage; // +0x840 ("bolt_chance_percentage")
    int32_t m_nBoltDamage;           // +0x844 ("bolt_damage")
    int32_t m_nBoltTargets;          // +0x848 ("bolt_targets")
    int32_t m_nBoltSearchRadius;     // +0x84c ("bolt_search_radius")
    int32_t m_nMaxBouncesPerUnit;    // +0x850 ("max_bounces_per_unit")
    float m_flChainDelayTime;        // +0x854 ("chain_delay_time")
    float m_flChainCooldown;         // +0x858 ("chain_cooldown")
    int32_t m_nSummonDamageIncrease; // +0x85c ("summon_damage_increase")
    CountdownTimer m_CooldownTimer;  // +0x860
};
static_assert(sizeof(CDAC_Modifier_Maelstrom_Rot1) == 0x870, "CDAC_Modifier_Maelstrom_Rot1 size");

// src: RTTI .?AVCDAC_Modifier_Maelstrom@@ (server.dll:0x27fe50, 326 B, 3ch, sizeof 0x880;
//      fields from OnCreated server.dll:0x272ba0)
class CDAC_Modifier_Maelstrom : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_Maelstrom() {}
    int32_t m_nBoltChancePercentage;      // +0x840 ("bolt_chance_percentage")
    int32_t m_nBoltDamage;                // +0x844 ("bolt_damage")
    int32_t m_nOffensiveDamage;           // +0x848 ("offensive_damage")
    int32_t m_nBoltTargets;               // +0x84c ("bolt_targets")
    int32_t m_nSupportTargets;            // +0x850 ("support_targets")
    int32_t m_nBoltSearchRadius;          // +0x854 ("bolt_search_radius")
    int32_t m_nMaxBouncesPerUnit;         // +0x858 ("max_bounces_per_unit")
    int32_t m_nSupportMaxBouncesPerUnit;  // +0x85c ("support_max_bounces_per_unit")
    float m_flChainDelayTime;             // +0x860 ("chain_delay_time")
    float m_flChainCooldown;              // +0x864 ("chain_cooldown")
    float m_flPercentageDecrease;         // +0x868 ("percentage_decrease")
    int32_t m_nReserved86c;               // +0x86c
    CountdownTimer m_CooldownTimer;       // +0x870
};
static_assert(sizeof(CDAC_Modifier_Maelstrom) == 0x880, "CDAC_Modifier_Maelstrom size");

// src: RTTI .?AVCDAC_Modifier_GlobalUnitChanges@@ (server.dll:0x2d4700, 333 B, 3ch, sizeof 0x858;
//      fields from work/src/server.dll/0x2c14b0_CDAC_Modifier_GlobalUnitChanges.cpp)
class CDAC_Modifier_GlobalUnitChanges : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_GlobalUnitChanges() {}
    CountdownTimer* m_pActiveTimer;   // +0x840
    CountdownTimer m_UnitChangeTimer; // +0x848
    CDAC_Modifier_GlobalUnitChanges() : m_pActiveTimer(nullptr) {}
};
static_assert(sizeof(CDAC_Modifier_GlobalUnitChanges) == 0x858, "CDAC_Modifier_GlobalUnitChanges size");

// src: RTTI .?AVCDAC_Modifier_DeathProphet_Exorcism@@ (server.dll:0x371ae0, 359 B, 3ch, sizeof 0x898;
//      fields from OnCreated server.dll:0x2f6eb0 & OnDestroy 0x2f8c60)
class CDAC_Modifier_DeathProphet_Exorcism : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_DeathProphet_Exorcism() {}
    CUtlVector<int32_t> m_vecSpirits; // +0x840
    CountdownTimer m_SpawnTimer;      // +0x858
    int32_t m_nRadius;                // +0x868 ("radius")
    int32_t m_nMaxRadius;             // +0x86c ("max_radius")
    int32_t m_nNumber;                // +0x870 ("number")
    int32_t m_nHealPercent;           // +0x874 ("heal_percent")
    int32_t m_nSpeed;                 // +0x878 ("speed")
    int32_t m_nDamage;                // +0x87c ("damage")
    int32_t m_nHitTargetRadius;       // +0x880 ("hit_target_radius")
    int32_t m_nHealAccumulated;       // +0x884 guess: uninitialized field between hit_target_radius and spirit_duration
    float m_flSpiritDuration;         // +0x888 ("spirit_duration")
    float m_flSpawnRate;              // +0x88c ("spawn_rate")
    float m_flPullAmount;             // +0x890 ("pull_amount")
    int32_t m_nSpiritsSpawned;        // +0x894
    CDAC_Modifier_DeathProphet_Exorcism() : m_nSpiritsSpawned(0) {}
};
static_assert(sizeof(CDAC_Modifier_DeathProphet_Exorcism) == 0x898, "CDAC_Modifier_DeathProphet_Exorcism size");

// src: RTTI .?AVCDAC_Modifier_Synergy_Void@@ (server.dll:0x376750, 386 B, 3ch, sizeof 0x8a8;
//      fields from OnCreated server.dll:0x3488b0)
class CDAC_Modifier_Synergy_Void : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_Synergy_Void() {}
    void* m_pSynergyDef;                    // +0x840
    int32_t m_nSynergyKeyword;              // +0x848 ("synergy_keyword")
    int32_t m_nSynergyLevelCache;           // +0x84c
    CUtlVector<int32_t> m_vecPureDamagePct; // +0x850 ("pure_damage_percent")
    CUtlVector<int32_t> m_vecProcChance;    // +0x868 ("proc_chance")
    CUtlVector<float> m_vecCooldown;        // +0x880 ("cooldown")
    CountdownTimer m_CooldownTimer;         // +0x898
};
static_assert(sizeof(CDAC_Modifier_Synergy_Void) == 0x8a8, "CDAC_Modifier_Synergy_Void size");

template <typename T>
class CModifierFactory : public IModifierFactory {
public:
    CDAC_Modifier* CreateNewModifier() override {
        T* pModifier = new T;
        pModifier->m_pFactory = this;
        return pModifier;
    }

    bool IsModifier(CDAC_Modifier* pModifier) override {
        if (pModifier->m_pFactory != nullptr) {
            return pModifier->m_pFactory == this;
        }
        return dynamic_cast<T*>(pModifier) != nullptr;
    }
};

template class CModifierFactory<CDAC_Modifier>;
template class CModifierFactory<CDAC_Modifier_TrollBonusBash>;
template class CModifierFactory<CDAC_Modifier_MaelstromOld>;
template class CModifierFactory<CDAC_Modifier_NecronomiconSummon>;
template class CModifierFactory<CDAC_Modifier_DemonSummon>;
template class CModifierFactory<CDAC_Modifier_Maelstrom_Rot1>;
template class CModifierFactory<CDAC_Modifier_Maelstrom>;
template class CModifierFactory<CDAC_Modifier_GlobalUnitChanges>;
template class CModifierFactory<CDAC_Modifier_DeathProphet_Exorcism>;
template class CModifierFactory<CDAC_Modifier_Synergy_Void>;
