#pragma once
// src: server.dll:0x769c80..0x769e09 (5ch, 393 B) / client.dll:0x71c4f0..0x71c679 (5ch, 393 B)
//      (CUtlHashMap<uint64_t, CUtlString>::~CUtlHashMap() in entity2 saverestore;
//       CVarBitVec::Resize server.dll:0xbefcc0, CVarBitVec::~CVarBitVec server.dll:0xbefc80).
// Reconstructed Source 2 header: saverestore_hashmap_ops.h
// (reads frozen source2/entity2saverestore.h and source2/tier1/kv3.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/entity2saverestore.h"
#include "source2/tier1/kv3.h"

class CVarBitVecSave {
public:
    int32_t m_numBits;            // +0x00
    int32_t m_numInts;            // +0x04 (read in server.dll:0xbefcc0)
    uint32_t m_iBitStringStorage; // +0x08 (inline single-word bit storage)
    uint32_t* m_pInt;             // +0x10 (allocated bit array when m_numInts > 1)

    ~CVarBitVecSave();            // src: server.dll:0xbefc80
    void Resize(int bits);        // src: server.dll:0xbefcc0
};

static_assert(sizeof(CVarBitVecSave) == 0x18, "CVarBitVecSave size mismatch");
static_assert(offsetof(CVarBitVecSave, m_pInt) == 0x10, "CVarBitVecSave::m_pInt offset mismatch");

template <typename K, typename V>
class CUtlHashMapSave {
public:
    struct Node_t {
        K m_key;             // +0x00
        V m_elem;            // +0x08
        int32_t m_iNextNode; // +0x10
    };

    CUtlVectorKV3<int32_t> m_vecHashBuckets; // +0x00..+0x17
    CVarBitVecSave m_bitsMigratedBuckets;    // +0x18..+0x2f
    CUtlMemoryKV3<Node_t> m_memNodes;        // +0x30..+0x3f
    int32_t m_iNodeFreeListHead;             // +0x40
    int32_t m_cElements;                     // +0x44
    int32_t m_nMaxElement;                   // +0x48
    int32_t m_nMinRehashSize;                // +0x4c
    int32_t m_nMaxRehashSize;                // +0x50

    bool IsValidIndex(int i) const {
        return i >= 0 && i < m_nMaxElement && m_memNodes.m_pMemory[i].m_iNextNode >= -1;
    }

    void RemoveAll() {
        if (m_cElements > 0) {
            for (int i = 0; i < m_nMaxElement; ++i) {
                if (IsValidIndex(i)) {
                    m_memNodes.m_pMemory[i].m_elem.~V();
                }
            }
        }
        m_cElements = 0;
        m_nMaxElement = 0;
        m_iNodeFreeListHead = -1;
        m_nMinRehashSize = -1;
        m_nMaxRehashSize = -1;
        m_bitsMigratedBuckets.Resize(0);
    }

    void Purge() {
        RemoveAll();
        m_vecHashBuckets.Purge();
        m_memNodes.Purge();
    }

    ~CUtlHashMapSave() {
        Purge();
    }
};

static_assert(sizeof(CUtlHashMapSave<uint64_t, CUtlStringSave>::Node_t) == 0x18, "CUtlHashMapSave::Node_t size mismatch");
static_assert(sizeof(CUtlHashMapSave<uint64_t, CUtlStringSave>) == 0x58, "CUtlHashMapSave size mismatch");
