// src: RTTI + schema + .data -0x60 descriptors (4 legacy src=None server.dll 279 B / 295 B ClassOpsDispatch
//      rows: 0x181080 CDAC_Ability_Morphling_Waveform 0x5b0, 0x189d10 CDAC_Ability_Dazzle_ShadowWave 0x5c0,
//      0x1836f0 CDAC_Ability_NaturesProphet_WrathOfNature 0x5c0, 0x183b50 CDAC_Ability_Lich_ChainFrost 0x5c0;
//      base ctor server.dll:0x0c9360 CDAC_Ability; zero frozen-header edits, zero ODR).
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include <new>
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

inline void* __CRTDECL operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }

namespace ServerClassOpsG9 {

enum ClassOp_t {
    CLASSOP_NEW = 2,
    CLASSOP_DELETE = 3,
    CLASSOP_PLACEMENT_NEW = 4,
    CLASSOP_DESTRUCT = 5,
    CLASSOP_RUN = 6,
};

struct AbilityVecRaw {
    int32_t m_Size;
    void* m_pMemory;
    int32_t m_nAlloc;
    int32_t m_nGrow;
    AbilityVecRaw() {
        m_Size = 0;
        m_pMemory = nullptr;
        m_nAlloc = 0;
        m_nGrow = 0;
    }
};
static_assert(sizeof(AbilityVecRaw) == 0x18, "AbilityVecRaw size");

class CServerDACAbilityBase {
public:
    CServerDACAbilityBase();
    virtual void* GetSchemaBinding();
    virtual ~CServerDACAbilityBase();
    uint8_t m_AbilityBody[0x538 - 0x08]; // RULE-EXCEPTION: filler-member, opaque server CDAC_Ability state (sizeof 0x538)
};
static_assert(sizeof(CServerDACAbilityBase) == 0x538, "CServerDACAbilityBase size");

template <typename T>
void* ClassOpsDispatch(int op, T* pObj) {
    switch (op) {
    case CLASSOP_NEW:
        return new T;
    case CLASSOP_DELETE:
        delete pObj;
        return reinterpret_cast<void*>(1);
    case CLASSOP_PLACEMENT_NEW:
        return ::new (pObj) T;
    case CLASSOP_DESTRUCT:
        pObj->~T();
        return reinterpret_cast<void*>(1);
    case CLASSOP_RUN:
        return pObj->GetSchemaBinding();
    }
    return nullptr;
}

} // namespace ServerClassOpsG9

class CDAC_Ability_Morphling_Waveform : public ServerClassOpsG9::CServerDACAbilityBase {
public:
    int32_t m_nProjectileID;                      // +0x538 (schema: m_nProjectileID)
    float m_vProjectileLocation[3];               // +0x53c (schema: m_vProjectileLocation)
    uint32_t m_hHitHero;                          // +0x548 (schema: m_hHitHero)
    uint32_t m_nAlign54C;                         // +0x54c (alignment before vector array)
    ServerClassOpsG9::AbilityVecRaw m_Vecs[4];    // +0x550..+0x5b0
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Morphling_Waveform()
        : m_nProjectileID(-1)
        , m_hHitHero(0xffffffffu)
    {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Morphling_Waveform() override;
};
static_assert(offsetof(CDAC_Ability_Morphling_Waveform, m_hHitHero) == 0x548, "Morphling_Waveform::m_hHitHero");
static_assert(sizeof(CDAC_Ability_Morphling_Waveform) == 0x5b0, "CDAC_Ability_Morphling_Waveform size");

class CDAC_Ability_Dazzle_ShadowWave : public ServerClassOpsG9::CServerDACAbilityBase {
public:
    int32_t m_iCurJumpCount;                      // +0x538 (schema: m_iCurJumpCount)
    float m_vCurTargetLoc[3];                     // +0x53c (schema: m_vCurTargetLoc)
    ServerClassOpsG9::AbilityVecRaw m_Vecs[5];    // +0x548..+0x5c0 (schema: m_hHitEntities + 4 special vecs)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Dazzle_ShadowWave() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Dazzle_ShadowWave() override;
};
static_assert(offsetof(CDAC_Ability_Dazzle_ShadowWave, m_Vecs) == 0x548, "Dazzle_ShadowWave::m_Vecs");
static_assert(sizeof(CDAC_Ability_Dazzle_ShadowWave) == 0x5c0, "CDAC_Ability_Dazzle_ShadowWave size");

class CDAC_Ability_NaturesProphet_WrathOfNature : public ServerClassOpsG9::CServerDACAbilityBase {
public:
    uint32_t m_SoundEventGuid;                    // +0x538 (schema: m_SoundEventGuid)
    uint32_t m_hTarget;                           // +0x53c
    ServerClassOpsG9::AbilityVecRaw m_Vecs[5];    // +0x540..+0x5b8
    int32_t m_iBounces;                           // +0x5b8 (schema: m_iBounces)
    uint32_t m_nAlign5BC;                         // +0x5bc (tail alignment)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_NaturesProphet_WrathOfNature()
        : m_SoundEventGuid(0)
        , m_hTarget(0xffffffffu)
    {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_NaturesProphet_WrathOfNature() override;
};
static_assert(offsetof(CDAC_Ability_NaturesProphet_WrathOfNature, m_iBounces) == 0x5b8, "NP_WrathOfNature::m_iBounces");
static_assert(sizeof(CDAC_Ability_NaturesProphet_WrathOfNature) == 0x5c0, "CDAC_Ability_NaturesProphet_WrathOfNature size");

class CDAC_Ability_Lich_ChainFrost : public ServerClassOpsG9::CServerDACAbilityBase {
public:
    uint32_t m_SoundEventGuid;                    // +0x538 (schema: m_SoundEventGuid)
    uint32_t m_hTarget;                           // +0x53c
    ServerClassOpsG9::AbilityVecRaw m_Vecs[5];    // +0x540..+0x5b8
    int32_t m_iBounces;                           // +0x5b8 (schema: m_iBounces)
    uint32_t m_nAlign5BC;                         // +0x5bc (tail alignment)
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Lich_ChainFrost()
        : m_SoundEventGuid(0)
        , m_hTarget(0xffffffffu)
    {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Lich_ChainFrost() override;
};
static_assert(offsetof(CDAC_Ability_Lich_ChainFrost, m_iBounces) == 0x5b8, "Lich_ChainFrost::m_iBounces");
static_assert(sizeof(CDAC_Ability_Lich_ChainFrost) == 0x5c0, "CDAC_Ability_Lich_ChainFrost size");

template void* ServerClassOpsG9::ClassOpsDispatch<CDAC_Ability_Morphling_Waveform>(int, CDAC_Ability_Morphling_Waveform*);
template void* ServerClassOpsG9::ClassOpsDispatch<CDAC_Ability_Dazzle_ShadowWave>(int, CDAC_Ability_Dazzle_ShadowWave*);
template void* ServerClassOpsG9::ClassOpsDispatch<CDAC_Ability_NaturesProphet_WrathOfNature>(int, CDAC_Ability_NaturesProphet_WrathOfNature*);
template void* ServerClassOpsG9::ClassOpsDispatch<CDAC_Ability_Lich_ChainFrost>(int, CDAC_Ability_Lich_ChainFrost*);
