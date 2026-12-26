// src: guess - releases 3 trailing strong resource handles at +0xb58..+0xb68 and chains to base dtor
// client.dll:0x97f530 (329 B) StrongHandleTripleHolder::~StrongHandleTripleHolder

#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"

struct StrongHandleTripleBase {
    uint64_t m_nFields[0xb58 / 8]; // +0x000..+0xb57
    ~StrongHandleTripleBase();     // src: client.dll:0x6e3b30
};
static_assert(sizeof(StrongHandleTripleBase) == 0xb58, "StrongHandleTripleBase size");

struct StrongHandleTripleHolder : StrongHandleTripleBase {
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes0; // +0xb58
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes1; // +0xb60
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes2; // +0xb68

    ~StrongHandleTripleHolder();
};
static_assert(offsetof(StrongHandleTripleHolder, m_hRes0) == 0xb58, "m_hRes0");
static_assert(offsetof(StrongHandleTripleHolder, m_hRes1) == 0xb60, "m_hRes1");
static_assert(offsetof(StrongHandleTripleHolder, m_hRes2) == 0xb68, "m_hRes2");

StrongHandleTripleHolder::~StrongHandleTripleHolder() {
}
