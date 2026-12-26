// src: RTTI .?AVC_DevtestHierarchy@@, client.dll:0x981c00 (317 B)
//      SchemaVirtualClassOps<C_DevtestHierarchy>
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/schemasystem/schema_class_binding.h"

class IPredictionCopyable { public: virtual void PredictionCopyStub(); };
class IParticlePropertyOuter {
public:
    virtual void ParticlePropertyStub();
    uint64_t m_aBody[(0x8d8 - 0x48) / 8];
};
class IBreakableWithPropData { public: virtual void BreakableStub(); };

class C_DynamicProp {
public:
    C_DynamicProp(); // src: client.dll:0x6e3a30
    virtual void* Schema_DynamicBinding();
    virtual ~C_DynamicProp();
    uint64_t m_aPrefix[6];
};
static_assert(sizeof(C_DynamicProp) == 0x38, "C_DynamicProp size");

class C_DynamicPropMI
    : public C_DynamicProp
    , public IPredictionCopyable
    , public IParticlePropertyOuter
    , public IBreakableWithPropData
{
public:
    uint64_t m_aBaseTail[(0xb18 - 0x8e0) / 8];
};
static_assert(sizeof(C_DynamicPropMI) == 0xb18, "C_DynamicPropMI size");

struct VectorInit {
    float x, y, z;
    VectorInit() : x(0.0f), y(0.0f), z(0.0f) {}
};

class C_DevtestHierarchy : public C_DynamicPropMI {
public:
    float m_vRotationAxis[3];          // +0xb18
    float m_flRotationSpeed;           // +0xb24
    int32_t m_nTestMode;               // +0xb28
    uint32_t m_hChild;                 // +0xb2c
    uint32_t m_attachName;             // +0xb30
    VectorInit m_vDynamicAttachOffset; // +0xb34
    int32_t m_nDynamicResetCount;      // +0xb40
    int32_t m_nDynamicDetachCount;     // +0xb44
    bool m_bChildIsDynamic;            // +0xb48
    bool m_bCreateChildSideChild;      // +0xb49
    uint16_t m_wAlignB4A;
    uint32_t m_alternateAttachName;    // +0xb4c
    uint32_t m_hAlternateParent;       // +0xb50
    uint32_t m_nAlignB54;
    uint64_t m_hAlternateModel;        // +0xb58
    uint64_t m_hOriginalModel;         // +0xb60
    uint64_t m_hClientSideChildModel;  // +0xb68
    float m_flEntityStartTime;         // +0xb70
    int32_t m_nTestIndex;              // +0xb74
    uint64_t m_nCurrType;              // +0xb78

    C_DevtestHierarchy()
        : m_hChild(0xffffffffu)
        , m_attachName(0)
        , m_nDynamicResetCount(1)
        , m_bChildIsDynamic(false)
        , m_bCreateChildSideChild(false)
        , m_alternateAttachName(0)
        , m_hAlternateParent(0xffffffffu)
        , m_hAlternateModel(0)
        , m_hOriginalModel(0)
        , m_hClientSideChildModel(0)
        , m_flEntityStartTime(0.0f)
        , m_nTestIndex(0)
    {
        m_nTestMode = 1;
        m_nCurrType = 0;
    }
};
static_assert(sizeof(C_DevtestHierarchy) == 0xb80, "C_DevtestHierarchy size");

template void* SchemaVirtualClassOps<C_DevtestHierarchy>(int, void*, const void*);
