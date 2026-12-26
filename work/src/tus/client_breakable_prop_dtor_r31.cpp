// src: RTTI (.?AVC_BreakableProp@@) / tail-called by C_DynamicProp::~C_DynamicProp (client.dll:0x6e3b30)
// client.dll:0x604f50 (207 B, build 552) - C_BreakableProp::~C_BreakableProp

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

struct BreakablePropVariant_t {
    void* m_pData;        // +0x00
    uint16_t m_nType;     // +0x08
    uint16_t m_nFlags;    // +0x0a
    uint32_t m_nReserved; // +0x0c

    ~BreakablePropVariant_t() {
        if (m_nFlags & 1u) {
            g_pMemAlloc->Free(m_pData);
            m_nFlags &= 0xfffeu;
        }
        m_pData = nullptr;
        m_nType = 0;
    }
};
static_assert(sizeof(BreakablePropVariant_t) == 0x10, "BreakablePropVariant_t");

struct BreakablePropOutput_t {
    BreakablePropVariant_t m_Value; // +0x00
    uint64_t m_nField10[3];         // +0x10..+0x27
};
static_assert(sizeof(BreakablePropOutput_t) == 0x28, "BreakablePropOutput_t");

class C_BaseAnimating {
public:
    ~C_BaseAnimating(); // src: client.dll:0x081f60

    uint64_t m_nBase00[287]; // +0x00..+0x8f7
};
static_assert(sizeof(C_BaseAnimating) == 0x8f8, "C_BaseAnimating");

class C_BreakableProp : public C_BaseAnimating {
public:
    ~C_BreakableProp();

    BreakablePropOutput_t m_Output8F8; // +0x8f8
    BreakablePropOutput_t m_Output920; // +0x920
    BreakablePropOutput_t m_Output948; // +0x948
};
static_assert(offsetof(C_BreakableProp, m_Output8F8) == 0x8f8, "m_Output8F8");
static_assert(offsetof(C_BreakableProp, m_Output948) == 0x948, "m_Output948");

C_BreakableProp::~C_BreakableProp() {
}
