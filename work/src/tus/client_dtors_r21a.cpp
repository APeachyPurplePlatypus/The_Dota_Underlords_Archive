// src: RTTI (.?AVIGameSystem@@, .?AVCTempEnts@@, .?AVITempEnts@@) in client.dll / server.dll (build 552)
// r21 batch 1: Priority 1 closes (+909 B):
//   client.dll:0x86c770 (337 B) + twin server.dll:0x89d840 (337 B)
//   client.dll:0xc83210 (235 B, atexit dtor for static g_TempEnts)

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"
#include "source2/tier1/utllinkedlist.h"

// --- client.dll:0x86c770 (337 B) + twin server.dll:0x89d840 (337 B) ---
// src: RTTI (.?AVIGameSystem@@)
class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

struct HashLinkNodeR21a {
    HashLinkNodeR21a* m_pNext;
};

struct HashBucketListR21a {
    HashLinkNodeR21a* m_pHead; // +0x00
    int32_t m_nCount;          // +0x08

    void Shutdown(); // src: client.dll:0x8846d0

    ~HashBucketListR21a() {
        Shutdown();
        if (m_pHead != nullptr) {
            for (HashLinkNodeR21a* pNode = m_pHead; pNode != nullptr; ) {
                HashLinkNodeR21a* pCur = pNode;
                pNode = pNode->m_pNext;
                g_pMemAlloc->Free(pCur);
            }
            m_pHead = nullptr;
            m_nCount = 0;
        }
    }
};

struct HashTableElem20R21a {
    int32_t m_nHash;         // +0x00
    uint8_t m_Payload[0x10]; // +0x04..+0x13 // RULE-EXCEPTION: filler-member, opaque 20-byte hash entry payload
};
static_assert(sizeof(HashTableElem20R21a) == 0x14, "HashTableElem20R21a size");

struct HashTable20R21a {
    CUtlMemory<HashTableElem20R21a, int32_t> m_Memory; // +0x00..+0x0f
    int32_t m_nCount;                                  // +0x10

    ~HashTable20R21a() {
        int32_t nRemaining = m_nCount;
        if (nRemaining != 0) {
            int32_t nAlloc = m_Memory.m_nAllocationCount;
            HashTableElem20R21a* pBase = m_Memory.m_pMemory;
            for (int32_t i = nAlloc - 1; i >= 0; --i) {
                if (pBase[i].m_nHash >= 0) {
                    pBase[i].m_nHash = static_cast<int32_t>(0x80000000);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nCount = 0;
        }
    }
};

class __declspec(novtable) CGameSystemHashOwnerR21a : public IGameSystem { // src: guess - game system owning bucket list, 20-byte hash table, and vector
public:
    uint64_t m_nReserved08;         // +0x08
    uint64_t m_nReserved10;         // +0x10
    HashBucketListR21a m_Buckets;   // +0x18..+0x27
    uint8_t m_State28[0x40];        // +0x28..+0x67 // RULE-EXCEPTION: filler-member, opaque subsystem state
    HashTable20R21a m_Table;        // +0x68..+0x7f
    uint64_t m_nReserved80;         // +0x80
    CUtlVector<void*> m_vecEntries; // +0x88..+0x9f

    ~CGameSystemHashOwnerR21a(); // src: client.dll:0x86c770 / server.dll:0x89d840
};
static_assert(offsetof(CGameSystemHashOwnerR21a, m_Buckets) == 0x18, "m_Buckets offset");
static_assert(offsetof(CGameSystemHashOwnerR21a, m_Table) == 0x68, "m_Table offset");
static_assert(offsetof(CGameSystemHashOwnerR21a, m_vecEntries) == 0x88, "m_vecEntries offset");

CGameSystemHashOwnerR21a::~CGameSystemHashOwnerR21a() {}

// --- client.dll:0xc83210 (235 B atexit dtor for static g_TempEnts) ---
// src: RTTI (.?AVITempEnts@@, .?AVCTempEnts@@)
class ITempEnts {
public:
    virtual ~ITempEnts() {}
};

struct TempEntElem8R21a_t {
    uint64_t m_nValue;
};
static_assert(sizeof(UtlLinkedListElem_t<TempEntElem8R21a_t, uint16_t>) == 0x10, "TempEnt list elem size");

class CTempEnts : public ITempEnts {
public:
    CUtlLinkedList<TempEntElem8R21a_t, uint16_t, false, uint16_t,
                   CUtlMemory<UtlLinkedListElem_t<TempEntElem8R21a_t, uint16_t>, uint16_t> >
        m_TempEntList; // +0x08

    virtual ~CTempEnts() {}
};

static CTempEnts g_TempEnts; // atexit dtor @ client.dll:0xc83210

void ForceEmitR21a(CGameSystemHashOwnerR21a* pSys) {
    pSys->~CGameSystemHashOwnerR21a();
}
