// src: RTTI (CModifierFactory<T>::CreateNewModifier derived-initializer siblings, server.dll)
// Verified byte-identical under MSVC 14.16 (`--profile valve --toolset 14.16`):
//   Default target (`0x3676e0`, `CDAC_Modifier_Synergy_Poisoner`, 259/259 B, 56/56 insns):
//     ./work/toolchain/compile.sh --profile valve --toolset 14.16 \
//       work/src/server.dll/0x3676e0_CModifierFactory_CreateNewModifier_Siblings.cpp
//   Compile other sibling archetypes individually by passing `-DMOD_TARGET=<NAME>` so
//   MSVC 14.16 inlines `CDAC_Modifier::CDAC_Modifier()` (matching the single-TU/unity layout):
//     MOD_SYNERGY_POISONER   (0x3676e0, 259 B, 1x CUtlVector)      — 38x 259 B twins
//     MOD_SYNERGY_ROGUE      (0x367840, 279 B, 2x CUtlVector)      — 11x 279 B twins
//     MOD_SATANIC            (0x295cf0, 245 B, int32_t = 0)        — 34x 245 B twins
//     MOD_ONFIRE             (0x2d5740, 246 B, uint64_t = 0)       — 31x 246 B twins (with bool)
//     MOD_DAZZLE_3STAR_BUFF  (0x1dfea0, 246 B, bool = false)
//     MOD_WINDRUNNER_SHACKLE (0x1e0cb0, 246 B, bool = true)
//     MOD_BRISTLEBACK_QUILL  (0x1e22c0, 249 B, CHandle default -1) — 21x 249 B twins
//     MOD_SVEN_KNIGHT_BONUS  (0x1e3870, 263 B, 2x bool + int = 1)  — 11x 263 B twins
//
// Combined sibling sweep matches 175 additional `CModifierFactory<T>::CreateNewModifier`
// functions (44,939 B) in `server.dll` (total 663 / 688 = 161,571 B across all sizes).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

inline void* operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

inline void operator delete(void* pMem) noexcept {}

class CDAC_Modifier;

class IModifierFactory {
public:
    virtual ~IModifierFactory() {}
    virtual CDAC_Modifier* CreateNewModifier() = 0;
    virtual bool IsModifier(CDAC_Modifier* pModifier) = 0;
};

class CBaseHandle {
public:
    static constexpr uint32_t INVALID_EHANDLE_INDEX = 0xFFFFFFFFu;
    uint32_t m_Index;

    CBaseHandle() = default;
    explicit CBaseHandle(uint32_t nIndex) : m_Index(nIndex) {}
    CBaseHandle& operator=(uint32_t nIndex) {
        m_Index = nIndex;
        return *this;
    }
};

struct CHandleDefault {
    uint32_t m_Index;
    CHandleDefault() : m_Index(CBaseHandle::INVALID_EHANDLE_INDEX) {}
};

struct CUtlVectorMember {
    int32_t m_Size;
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    CUtlVectorMember()
        : m_Size(0)
        , m_pMemory(nullptr)
        , m_nAllocationCount(0)
        , m_nGrowSize(0)
    {}
};

struct CModifierParticleVectors {
    int32_t m_nParticlesSize;
    void* m_pParticlesMemory;
    int32_t m_nParticlesAllocCount;
    int32_t m_nParticlesGrowSize;
    int32_t m_nSecondarySize;
    void* m_pSecondaryMemory;
    int32_t m_nSecondaryAllocCount;
    int32_t m_nSecondaryGrowSize;

    CModifierParticleVectors()
        : m_nParticlesSize(0)
        , m_pParticlesMemory(nullptr)
        , m_nParticlesAllocCount(0)
        , m_nParticlesGrowSize(0)
        , m_nSecondarySize(0)
        , m_pSecondaryMemory(nullptr)
        , m_nSecondaryAllocCount(0)
        , m_nSecondaryGrowSize(0)
    {}
};

struct CModifierParticleStorage {
    uint8_t m_InlineParticles[0x778];

    CModifierParticleStorage() {
        memset(m_InlineParticles, 0, sizeof(m_InlineParticles));
    }
};

class CDOTA_Buff {
public:
    virtual ~CDOTA_Buff() {}

    void* m_pOwner;                        // +0x08
    IModifierFactory* m_pFactory;          // +0x10
    uint64_t m_nSerialNumber;              // +0x18
    uint64_t m_class;                      // +0x20
    uint32_t m_classToken;                 // +0x28
    int32_t m_nClassTokenPad;              // +0x2c
    const char* m_szModifierAura;          // +0x30
    uint64_t m_nModifierAuraFlags;         // +0x38
    int32_t m_iIndex;                      // +0x40
    float m_flCreationTime;                // +0x44
    int32_t m_iCreationFrame;              // +0x48
    float m_flLastAppliedTime;             // +0x4c
    float m_flDuration;                    // +0x50
    float m_flDieTime;                     // +0x54
    CBaseHandle m_hCaster;                 // +0x58
    CBaseHandle m_hAbility;                // +0x5c
    CBaseHandle m_hParent;                 // +0x60
    CBaseHandle m_hAuraOwner;              // +0x64
    int32_t m_iStackCount;                 // +0x68
    int16_t m_iAuraSearchTeam;             // +0x6c
    int16_t m_iAuraSearchType;             // +0x6e
    int32_t m_iAuraSearchFlags;            // +0x70
    int32_t m_iAuraRadius;                 // +0x74
    int32_t m_iTeam;                       // +0x78
    int32_t m_iAttributes;                 // +0x7c
    int32_t m_iSynergyLevel;               // +0x80
    int32_t m_iSynergyKeyword;             // +0x84
    uint8_t m_nSchemaFlags88;              // +0x88
    uint8_t m_nSchemaFlags89;              // +0x89
    uint8_t m_bIsAura : 1;                 // +0x8a
    uint8_t m_bIsAuraActiveOnDeath : 1;
    uint8_t m_bMarkedForDeletion : 1;
    bool m_bPurgedDestroy;                 // +0x8b
    float m_flPreviousTick;                // +0x8c
    float m_flThinkInterval;               // +0x90
    float m_flThinkTimeAccumulator;        // +0x94
    CModifierParticleVectors m_iParticles; // +0x98

    CDOTA_Buff()
        : m_pOwner(nullptr)
        , m_class(0)
        , m_classToken(0)
        , m_szModifierAura(nullptr)
        , m_hCaster(CBaseHandle::INVALID_EHANDLE_INDEX)
        , m_hParent(CBaseHandle::INVALID_EHANDLE_INDEX)
        , m_hAuraOwner(CBaseHandle::INVALID_EHANDLE_INDEX)
    {
        m_pFactory = nullptr;
        m_nModifierAuraFlags = 0x33333;
        m_iStackCount = 0;
        m_bMarkedForDeletion = 0;
    }
};

class CDAC_Modifier : public CDOTA_Buff {
public:
    virtual ~CDAC_Modifier() {}
    CModifierParticleStorage m_ParticleStorage; // +0xc8..0x840

    CDAC_Modifier() {
        m_iAttributes = 0;
        m_iSynergyLevel = 0;
        m_hAbility = CBaseHandle::INVALID_EHANDLE_INDEX;
        m_bPurgedDestroy = false;
    }
};

static_assert(sizeof(CDAC_Modifier) == 0x840, "CDAC_Modifier size mismatch");

class CDAC_Modifier_Synergy_Poisoner : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_Synergy_Poisoner() {}
    uint64_t m_nSynergyState0;      // +0x840
    uint64_t m_nSynergyState1;      // +0x848
    CUtlVectorMember m_vecTargets;  // +0x850
};
static_assert(sizeof(CDAC_Modifier_Synergy_Poisoner) == 0x868, "size mismatch");

class CDAC_Modifier_Synergy_Rogue : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_Synergy_Rogue() {}
    uint64_t m_nSynergyState0;        // +0x840
    uint64_t m_nSynergyState1;        // +0x848
    CUtlVectorMember m_vecPrimary;    // +0x850
    CUtlVectorMember m_vecSecondary;  // +0x868
};
static_assert(sizeof(CDAC_Modifier_Synergy_Rogue) == 0x880, "size mismatch");

class CDAC_Modifier_Satanic : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_Satanic() {}
    int32_t m_nCooldownState;  // +0x840
    int32_t m_nExtraState;     // +0x844
    CDAC_Modifier_Satanic() : m_nCooldownState(0) {}
};
static_assert(sizeof(CDAC_Modifier_Satanic) == 0x848, "size mismatch");

class CDAC_Modifier_OnFire : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_OnFire() {}
    uint64_t m_nBurnState;  // +0x840
    CDAC_Modifier_OnFire() : m_nBurnState(0) {}
};
static_assert(sizeof(CDAC_Modifier_OnFire) == 0x848, "size mismatch");

class CDAC_Modifier_Dazzle_3star_Buff : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_Dazzle_3star_Buff() {}
    int32_t m_nEffectState;  // +0x840
    bool m_bTriggered;       // +0x844
    CDAC_Modifier_Dazzle_3star_Buff() : m_bTriggered(false) {}
};
static_assert(sizeof(CDAC_Modifier_Dazzle_3star_Buff) == 0x848, "size mismatch");

class CDOTA_Modifier_Windrunner_ShackleShot : public CDAC_Modifier {
public:
    virtual ~CDOTA_Modifier_Windrunner_ShackleShot() {}
    bool m_bLatched;  // +0x840
    CDOTA_Modifier_Windrunner_ShackleShot() : m_bLatched(true) {}
};
static_assert(sizeof(CDOTA_Modifier_Windrunner_ShackleShot) == 0x848, "size mismatch");

class CDAC_Modifier_Bristleback_QuillSpray : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_Bristleback_QuillSpray() {}
    CHandleDefault m_hTarget;  // +0x840
    int32_t m_nStacks;         // +0x844
};
static_assert(sizeof(CDAC_Modifier_Bristleback_QuillSpray) == 0x848, "size mismatch");

class CDAC_Modifier_Sven_Knight_Bonus : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_Sven_Knight_Bonus() {}
    int32_t m_nTierValue0;  // +0x840
    bool m_bBonusActive0;   // +0x844
    int32_t m_nTierValue1;  // +0x848
    bool m_bBonusActive1;   // +0x84c
    int32_t m_nTierValue2;  // +0x850
    int32_t m_nTierCount;   // +0x854
    uint64_t m_nExtraData;  // +0x858
    CDAC_Modifier_Sven_Knight_Bonus()
        : m_bBonusActive0(false)
        , m_bBonusActive1(false)
        , m_nTierCount(1)
    {}
};
static_assert(sizeof(CDAC_Modifier_Sven_Knight_Bonus) == 0x860, "size mismatch");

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

#if defined(MOD_SYNERGY_ROGUE)
template class CModifierFactory<CDAC_Modifier_Synergy_Rogue>;
#elif defined(MOD_SATANIC)
template class CModifierFactory<CDAC_Modifier_Satanic>;
#elif defined(MOD_ONFIRE)
template class CModifierFactory<CDAC_Modifier_OnFire>;
#elif defined(MOD_DAZZLE_3STAR_BUFF)
template class CModifierFactory<CDAC_Modifier_Dazzle_3star_Buff>;
#elif defined(MOD_WINDRUNNER_SHACKLE)
template class CModifierFactory<CDOTA_Modifier_Windrunner_ShackleShot>;
#elif defined(MOD_BRISTLEBACK_QUILL)
template class CModifierFactory<CDAC_Modifier_Bristleback_QuillSpray>;
#elif defined(MOD_SVEN_KNIGHT_BONUS)
template class CModifierFactory<CDAC_Modifier_Sven_Knight_Bonus>;
#else
template class CModifierFactory<CDAC_Modifier_Synergy_Poisoner>;
#endif
