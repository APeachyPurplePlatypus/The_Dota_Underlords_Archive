// src: client.dll SchemaClassOps Batch 6 R16:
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

struct ParticleIndex_t {
    int32_t m_Value;
    ParticleIndex_t() : m_Value(-1) {}
};

struct CUtlSymbolLargeInit {
    uint64_t m_pVal;
    CUtlSymbolLargeInit() : m_pVal(0) {}
};

struct ElectrifiedStateInit {
    bool m_bVal;
    ElectrifiedStateInit() : m_bVal(false) {}
};

class C_FuncElectrifiedVolume : public C_BaseModelEntityMI {
public:
    ParticleIndex_t m_nParticleIndex;   // +0x6e8
    CUtlSymbolLargeInit m_pEffectName;  // +0x6f0
    ElectrifiedStateInit m_bState;      // +0x6f8

    C_FuncElectrifiedVolume() {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct ElectrifiedParticleTag {};
        SchemaAtomicTypeStorage<ElectrifiedParticleTag>::s_pType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(C_FuncElectrifiedVolume) == 0x700, "C_FuncElectrifiedVolume size");

template void* SchemaVirtualClassOpsWithFieldTypes<C_FuncElectrifiedVolume>(int, void*, const void*);
