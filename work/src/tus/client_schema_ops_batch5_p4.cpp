// src: client.dll SchemaClassOps Batch 5 P4 (3 canonical 14.29.30148 funcs = 1,224 B):
//      0x304250 SchemaVirtualClassOpsWithFieldTypes<C_EntityDissolve> (476 B)
//      0x304ed0 SchemaVirtualClassOpsWithFieldTypes<C_FuncCombineBarrier> (376 B)
//      0x3050a0 SchemaVirtualClassOpsWithFieldTypes<C_FuncElectrifiedVolume> (372 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/schemasystem/schema_class_binding.h"

class IPredictionCopyable { public: virtual void PredictionCopyStub(); };
class IParticlePropertyOuter { public: virtual void ParticlePropertyStub(); };
class IMotionEvent { public: virtual void MotionEventStub(); };

class C_BaseModelEntity {
public:
    C_BaseModelEntity(); // src: client.dll:0x5fe360
    virtual void* Schema_DynamicBinding();
    virtual ~C_BaseModelEntity();
    uint64_t m_aPrefix[6];
};
static_assert(sizeof(C_BaseModelEntity) == 0x38, "C_BaseModelEntity size");

class C_BaseModelEntityMI : public C_BaseModelEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint64_t m_aBody[(0x6e8 - 0x48) / 8];
};
static_assert(sizeof(C_BaseModelEntityMI) == 0x6e8, "C_BaseModelEntityMI size");

// ============================================================================
// 1. client.dll:0x304250 (476 B) — C_EntityDissolve
// ============================================================================
class C_EntityDissolve : public C_BaseModelEntityMI, public IMotionEvent {
public:
    uint64_t m_flFadeInStart;     // +0x6f0
    uint64_t m_flFadeInLength;    // +0x6f8
    uint64_t m_flFadeOutModelStart; // +0x700
    uint32_t m_flFadeOutModelLength; // +0x708
    uint32_t m_nDissolvePad;      // +0x70c
    uint64_t m_vDissolverOrigin;  // +0x710
    uint64_t m_flStartTime;       // +0x718
    uint32_t m_nDissolveType;     // +0x720
    bool m_bCoreExplode;          // +0x724
    bool m_bLinkedToServerEnt;    // +0x725
    uint64_t m_ullTail;           // +0x728

    C_EntityDissolve()
        : m_flFadeInStart(0)
        , m_flFadeInLength(0)
        , m_flFadeOutModelStart(0)
        , m_flFadeOutModelLength(0)
        , m_vDissolverOrigin(0)
        , m_flStartTime(0)
        , m_nDissolveType(0)
        , m_ullTail(0)
        , m_bCoreExplode(false)
        , m_bLinkedToServerEnt(true)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct DissolveTypeTag {};
        SchemaAtomicTypeStorage<DissolveTypeTag>::s_pType =
            pScope->FindType_DeclaredEnum("EntityDisolveType_t");
    }
};
static_assert(sizeof(C_EntityDissolve) == 0x730, "C_EntityDissolve size");

struct ParticleIndex_t {
    int32_t m_Value;
    ParticleIndex_t() : m_Value(-1) {}
};

// ============================================================================
// 2. client.dll:0x304ed0 (376 B) — C_FuncCombineBarrier
// ============================================================================
class C_FuncCombineBarrier : public C_BaseModelEntityMI {
public:
    uint64_t m_pBarrierData;           // +0x6e8
    ParticleIndex_t m_nParticleIndex;  // +0x6f0
    uint64_t m_ullBarrierMid;          // +0x6f8
    uint32_t m_nBarrierFlags;          // +0x700

    C_FuncCombineBarrier()
        : m_pBarrierData(0)
        , m_ullBarrierMid(0)
        , m_nBarrierFlags(0)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct BarrierParticleTag {};
        SchemaAtomicTypeStorage<BarrierParticleTag>::s_pType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(C_FuncCombineBarrier) == 0x708, "C_FuncCombineBarrier size");

// ============================================================================
// 3. client.dll:0x3050a0 (372 B) — C_FuncElectrifiedVolume
// ============================================================================
class C_FuncElectrifiedVolume : public C_BaseModelEntityMI {
public:
    ParticleIndex_t m_nParticleIndex;  // +0x6e8
    uint64_t m_pEffectName;            // +0x6f0
    bool m_bState;                     // +0x6f8

    C_FuncElectrifiedVolume()
    {
        m_pEffectName = 0;
        m_bState = false;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct ElectrifiedParticleTag {};
        SchemaAtomicTypeStorage<ElectrifiedParticleTag>::s_pType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(C_FuncElectrifiedVolume) == 0x700, "C_FuncElectrifiedVolume size");

template void* SchemaVirtualClassOpsWithFieldTypes<C_EntityDissolve>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_FuncCombineBarrier>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_FuncElectrifiedVolume>(int, void*, const void*);
