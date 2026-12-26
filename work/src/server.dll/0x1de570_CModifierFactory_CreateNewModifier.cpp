// src: RTTI (`?$CModifierFactory@VCDAC_Modifier_Lifestealer_Rage@@::CreateNewModifier`, server.dll @ 0x1de570, 239 B)
// Verified byte-identical (239/239 B, 53/53 insns, 3/3 relocs) under MSVC 14.16:
//   ./work/toolchain/compile.sh --profile valve --toolset 14.16 work/src/server.dll/0x1de570_CModifierFactory_CreateNewModifier.cpp
//
// Root cause of post-memset `[rbx+0x5c]` / `[rbx]` scheduling order:
//   `m_hAbility` (+0x5c) is a Source 2 `CBaseHandle` (CHandle) whose `operator=(uint32_t)`
//   returns `*this`. In MSVC 14.16, the member `operator=` IR causes the scheduler to place
//   `mov dword ptr [rbx+0x5c], 0xffffffff` before the derived vptr store `mov [rbx], rax`,
//   while `m_bPurgedDestroy = false` (+0x8b) in `CDAC_Modifier::CDAC_Modifier()` lands after
//   `mov rax, rbx`.
//
// Twins: instantiating `CModifierFactory<T>` across derived `CDAC_Modifier` sizes
// (`0x840..0x880` step 8) matches all 488 x 239 B = 116,632 B `CreateNewModifier` twins
// in `server.dll` (including Twin Families #1 0x1de570 [255x], #4 0x1df860 [102x], and
// #7 0x1dda30 [96x]).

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

static_assert(sizeof(CDOTA_Buff) == 0xc8, "CDOTA_Buff size mismatch");
static_assert(sizeof(CDAC_Modifier) == 0x840, "CDAC_Modifier size mismatch");
static_assert(offsetof(CDAC_Modifier, m_pFactory) == 0x10, "m_pFactory offset mismatch");
static_assert(offsetof(CDAC_Modifier, m_hCaster) == 0x58, "m_hCaster offset mismatch");
static_assert(offsetof(CDAC_Modifier, m_hAbility) == 0x5c, "m_hAbility offset mismatch");
static_assert(offsetof(CDAC_Modifier, m_iAttributes) == 0x7c, "m_iAttributes offset mismatch");
static_assert(offsetof(CDAC_Modifier, m_bPurgedDestroy) == 0x8b, "m_bPurgedDestroy offset mismatch");
static_assert(offsetof(CDAC_Modifier, m_iParticles) == 0x98, "m_iParticles offset mismatch");
static_assert(offsetof(CDAC_Modifier, m_ParticleStorage) == 0xc8, "m_ParticleStorage offset mismatch");

class CDAC_Modifier_Lifestealer_Rage : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_Lifestealer_Rage() {}
    uint64_t m_nModifierState; // +0x840
};

static_assert(sizeof(CDAC_Modifier_Lifestealer_Rage) == 0x848, "CDAC_Modifier_Lifestealer_Rage size mismatch");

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

template class CModifierFactory<CDAC_Modifier_Lifestealer_Rage>;
