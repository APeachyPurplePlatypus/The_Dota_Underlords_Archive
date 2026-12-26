// src: RTTI (.?AVC_DynamicProp@@ at client.dll:0xe52700/0xe526a0/0xe52ff0/0xe52f68)
// client.dll:0x6e3b30 (359 B, build 552) - C_DynamicProp::~C_DynamicProp

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

struct DynamicPropVariant_t {
    void* m_pData;        // +0x00
    uint16_t m_nType;     // +0x08
    uint16_t m_nFlags;    // +0x0a
    uint32_t m_nReserved; // +0x0c

    ~DynamicPropVariant_t() {
        if (m_nFlags & 1u) {
            g_pMemAlloc->Free(m_pData);
            m_nFlags &= 0xfffeu;
        }
        m_pData = nullptr;
        m_nType = 0;
    }
};
static_assert(sizeof(DynamicPropVariant_t) == 0x10, "DynamicPropVariant_t");

struct DynamicPropOutput_t {
    DynamicPropVariant_t m_Value; // +0x00
    uint64_t m_nField10[3];       // +0x10..+0x27
};
static_assert(sizeof(DynamicPropOutput_t) == 0x28, "DynamicPropOutput_t");

class IHandleEntity {
public:
    virtual void HandleEntityAnchor() {}
    uint64_t m_nBase08[6]; // +0x08..+0x37
};
static_assert(sizeof(IHandleEntity) == 0x38, "IHandleEntity");

class IPredictionCopyable {
public:
    virtual void PredictionCopyableAnchor() {}
};

class IParticlePropertyOuter {
public:
    virtual void ParticlePropertyOuterAnchor() {}
    uint64_t m_nMid48[274]; // +0x48..+0x8d7
};
static_assert(sizeof(IParticlePropertyOuter) == 0x898, "IParticlePropertyOuter");

class IBreakableWithPropData {
public:
    virtual void BreakableWithPropDataAnchor() {}
    uint64_t m_nTail8E0[36]; // +0x8e0..+0x9ff
};
static_assert(sizeof(IBreakableWithPropData) == 0x128, "IBreakableWithPropData");

class C_BreakableProp
    : public IHandleEntity
    , public IPredictionCopyable
    , public IParticlePropertyOuter
    , public IBreakableWithPropData {
public:
    ~C_BreakableProp(); // src: client.dll:0x604f50
};
static_assert(sizeof(C_BreakableProp) == 0xa00, "C_BreakableProp");

class C_DynamicProp : public C_BreakableProp {
public:
    void HandleEntityAnchor() override {}
    void PredictionCopyableAnchor() override {}
    void ParticlePropertyOuterAnchor() override {}
    void BreakableWithPropDataAnchor() override {}
    ~C_DynamicProp();

    DynamicPropOutput_t m_OutputA00; // +0xa00
    DynamicPropOutput_t m_OutputA28; // +0xa28
    DynamicPropOutput_t m_OutputA50; // +0xa50
    DynamicPropOutput_t m_OutputA78; // +0xa78
    DynamicPropOutput_t m_OutputAA0; // +0xaa0
};
static_assert(offsetof(C_DynamicProp, m_OutputA00) == 0xa00, "m_OutputA00");
static_assert(offsetof(C_DynamicProp, m_OutputAA0) == 0xaa0, "m_OutputAA0");

C_DynamicProp::~C_DynamicProp() {
}
