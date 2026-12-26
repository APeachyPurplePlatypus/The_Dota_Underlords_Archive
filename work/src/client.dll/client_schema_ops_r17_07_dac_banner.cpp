// src: RTTI .?AVC_DAC_Banner@@, client.dll:0x60a670 (325 B)
//      SchemaVirtualClassOps<C_DAC_Banner>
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

struct BannerSubObject {
    BannerSubObject(); // src: client.dll:0x077960
    uint64_t m_aSub[(0xc58 - 0xb28) / 8];
};

extern uint64_t g_Unknown_1052a50;

class C_DAC_Banner : public C_DynamicPropMI {
public:
    bool m_bDirty;           // +0xb18
    uint8_t m_aAlignB19[7];
    bool m_bTeamFlag;        // +0xb20
    uint8_t m_aAlignB21[7];
    BannerSubObject m_Sub;   // +0xb28
    uint32_t m_nValC58;      // +0xc58
    uint32_t m_nAlignC5C;
    uint64_t m_nValC60;      // +0xc60
    uint64_t m_nValC68;      // +0xc68
    uint64_t m_nValC70;      // +0xc70
    uint64_t m_nValC78;      // +0xc78
    uint32_t m_nValC80;      // +0xc80
    uint32_t m_nAlignC84;
    uint64_t m_nValC88;      // +0xc88
    uint64_t m_nValC90;      // +0xc90
    uint32_t m_nValC98;      // +0xc98
    uint32_t m_nAlignC9C;
    uint64_t m_nValCA0;      // +0xca0
    uint64_t m_nValCA8;      // +0xca8

    C_DAC_Banner()
        : m_bDirty(false)
        , m_bTeamFlag(false)
        , m_nValC58(0)
        , m_nValC60(0)
        , m_nValC68(0)
        , m_nValC70(g_Unknown_1052a50)
        , m_nValC78(0)
        , m_nValC80(0)
        , m_nValC88(0)
        , m_nValC90(0)
        , m_nValC98(0)
        , m_nValCA0(0)
        , m_nValCA8(0)
    {}
};
static_assert(sizeof(C_DAC_Banner) == 0xcb0, "C_DAC_Banner size");

template void* SchemaVirtualClassOps<C_DAC_Banner>(int, void*, const void*);
