// src: guess - derived class destructor freeing two heap-flagged strings, a strong resource handle, and chaining to base dtor
// client.dll:0x7a3da0 (247 B, build 552)

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/client_deferred_light_base.h"
#include "source2/tier0_memalloc.h"

struct CFlaggedString {
    char* m_pData;      // +0x00
    uint16_t m_nLen;    // +0x08
    uint16_t m_nFlags;  // +0x0a

    ~CFlaggedString() {
        if ((m_nFlags & 1) != 0) {
            g_pMemAlloc->Free(m_pData);
            m_nFlags &= static_cast<uint16_t>(~1);
        }
        m_pData = nullptr;
        m_nLen = 0;
    }
};
static_assert(sizeof(CFlaggedString) == 0x10, "CFlaggedString size");

class CBaseEntityWithHandle {
public:
    ~CBaseEntityWithHandle(); // src: client.dll:0x81f60
    uint64_t m_nBaseState[0x114]; // +0x00..+0x8a0 // RULE-EXCEPTION: filler-member, opaque base class layout before +0x8a0
};
static_assert(sizeof(CBaseEntityWithHandle) == 0x8a0, "CBaseEntityWithHandle size");

class CEntityWithTwoStrings : public CBaseEntityWithHandle {
public:
    CDefLightStrongHandle m_hResource; // +0x8a0
    uint64_t m_nHandleAux[3];          // +0x8a8..+0x8c0
    CFlaggedString m_Str1;             // +0x8c0
    uint64_t m_nStr1Aux[3];            // +0x8d0..+0x8e8
    CFlaggedString m_Str2;             // +0x8e8

    ~CEntityWithTwoStrings();
};
static_assert(offsetof(CEntityWithTwoStrings, m_hResource) == 0x8a0, "m_hResource");
static_assert(offsetof(CEntityWithTwoStrings, m_Str1) == 0x8c0, "m_Str1");
static_assert(offsetof(CEntityWithTwoStrings, m_Str2) == 0x8e8, "m_Str2");

CEntityWithTwoStrings::~CEntityWithTwoStrings() {
}
