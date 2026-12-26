// src: disasm server.dll:0xb1c790 (constructor) and 0xb2c8c0 (CUtlTSHash::Purge) / client.dll:0xa4ad90: a local object of the map entity spawn functions server.dll:0xb21ee0 and 0xb23330

#include "source2/tier1/utltshash.h"
#include "source2/tier1/utlvector.h"

struct EntitySpawnHashValue_t { // guess: name; only the size (three words) is known
    void* m_pValue0;
    void* m_pValue1;
    void* m_pValue2;
};

struct CEntitySpawnScratch { // guess: name
    CEntitySpawnScratch();
    ~CEntitySpawnScratch(); // src: server.dll:0xb1d4d0

    CUtlTSHash<EntitySpawnHashValue_t, 16> m_Hash; // +0x000
    CUtlVector<void*> m_Vector140;                 // +0x140 guess: element type
    CUtlVector<void*> m_Vector158;                 // +0x158 guess: element type
    CUtlVector<void*> m_Vector170;                 // +0x170 guess: element type
};
static_assert(offsetof(CEntitySpawnScratch, m_Vector140) == 0x140, "CEntitySpawnScratch::m_Vector140 offset");

CEntitySpawnScratch::CEntitySpawnScratch() : m_Hash(4) {}

template void CUtlTSHash<EntitySpawnHashValue_t, 16>::Purge(); // called by the destructor and by server.dll:0xb23330
