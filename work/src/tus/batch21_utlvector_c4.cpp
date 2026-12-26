// src: guess - CUtlVector<T> AddToTail / EnsureCount wrappers (batch 21)
#include <cstdint>
#include "source2/tier1/utlvector.h"

// src: guess - client.dll:0x076880 (CDACClientUI::AddListener, 228 B, m_vecItems at +0x30)
class CDACClientUIListenerHolder {
public:
    uint64_t m_header[6];
    CUtlVector<void*> m_vecItems;

    void AddItem(void* pItem);
};
static_assert(offsetof(CDACClientUIListenerHolder, m_vecItems) == 0x30, "m_vecItems offset");

void CDACClientUIListenerHolder::AddItem(void* pItem) {
    m_vecItems.AddToTail(pItem);
}

// src: guess - client.dll:0x2b36a0 / server.dll:0x3f2a00 (228 B, g_pListManager->m_vecItems at +0x60)
struct CListManager {
    uint64_t m_header[12];
    CUtlVector<void*> m_vecItems;
};
static_assert(offsetof(CListManager, m_vecItems) == 0x60, "CListManager::m_vecItems offset");

extern CListManager* g_pListManager;

class CListManagerRegistrar {
public:
    void AddItem(void* pItem);
};

void CListManagerRegistrar::AddItem(void* pItem) {
    g_pListManager->m_vecItems.AddToTail(pItem);
}

// src: guess - client.dll:0x8b7b60 / server.dll:0x9630c0 (280 B, 0x70 B element with embedded CUtlVector)
class CVirtualRecord112 {
public:
    virtual ~CVirtualRecord112();

    uint64_t m_q08;
    uint64_t m_q10;
    uint32_t m_n18;
    int32_t m_n1c;
    uint64_t m_q20;
    uint32_t m_n28;
    uint32_t m_n2c;
    uint64_t m_q30;
    uint64_t m_q38;
    uint64_t m_q40;
    uint8_t m_b48;
    uint8_t m_b49;
    uint16_t m_w4a;
    uint32_t m_n4c;
    CUtlVector<uint64_t> m_vec50;
    uint16_t m_w68;
    uint16_t m_w6a;
    uint32_t m_n6c;

    CVirtualRecord112()
        : m_q08(0)
        , m_q10(0)
        , m_n18(0xffffu)
        , m_n1c(-1)
        , m_q20(0)
        , m_n28(0)
        , m_q30(0)
        , m_q38(0)
        , m_q40(0)
        , m_b48(0)
        , m_w68(0xffffu)
    {
    }
};
static_assert(sizeof(CVirtualRecord112) == 0x70, "CVirtualRecord112 size");

// src: guess - client.dll:0x08dc50 (238 B, 0x78 B element initializing two uint16_t handles at +0x58/+0x5c to 0xffff)
struct CRecord120Handles {
    uint64_t m_head[11];
    uint16_t m_h58;
    uint16_t m_w5a;
    uint16_t m_h5c;
    uint16_t m_w5e;
    uint64_t m_tail[3];

    CRecord120Handles() : m_h58(0xffffu), m_h5c(0xffffu) {}
};
static_assert(sizeof(CRecord120Handles) == 0x78, "CRecord120Handles size");
static_assert(offsetof(CRecord120Handles, m_h58) == 0x58, "m_h58 offset");
static_assert(offsetof(CRecord120Handles, m_h5c) == 0x5c, "m_h5c offset");

template int CUtlVector<CVirtualRecord112>::AddToTail();
template int CUtlVector<CRecord120Handles>::AddToTail();
