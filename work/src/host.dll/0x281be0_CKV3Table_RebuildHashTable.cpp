// src: kv3lib/kv3table.cpp (host.dll:0x281be0 / server.dll:0xb5f8d0 / client.dll:0xaac1f0, 547 B 3-chunk CHAININFO x3;
//      CKV3Table::RebuildHashTable, called by CKV3Table::FindMemberVal and AddMember; reuses shared tier1/kv3.h + utlhashtable.h read-only).
// Canonical recipe: area=tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include "source2/tier1/kv3.h"
#include "source2/tier1/utlhashtable.h"

struct CKV3MemberNameHashEq {
    bool operator()(CKV3MemberNameHash a, CKV3MemberNameHash b) const {
        return a.m_nHashCode == b.m_nHashCode;
    }
};

struct CKV3MemberNameHashFunctor {
    uint32_t operator()(CKV3MemberNameHash a) const {
        return a.m_nHashCode;
    }
};

struct CKV3TableHashOps : public CUtlHashtable<uint32_t, int> {
    int DoLookupToken(CKV3MemberNameHash key, uint32_t hash, int* pPrev) const {
        if (m_nCount == 0) {
            return -1;
        }
        uint32_t mask = static_cast<uint32_t>(m_table.m_nAllocationCount - 1);
        Entry_t* pTable = m_table.m_pMemory;
        uint32_t home = hash & mask;
        uint32_t slot = home;
        uint32_t first = pTable[home].m_nFlagsAndHash;
        if (((first & mask) | static_cast<uint32_t>(static_cast<int32_t>(first) >> 31)) != home) {
            return -1;
        }
        int prev = -1;
        while (true) {
            Entry_t& entry = pTable[slot];
            uint32_t f = entry.m_nFlagsAndHash;
            if (((f & mask) | static_cast<uint32_t>(static_cast<int32_t>(f) >> 31)) == home) {
                if (((f ^ hash) & 0x3FFFFFFFu) == 0 && CKV3MemberNameHashEq()(key, CKV3MemberNameHash(entry.m_KV.m_Key))) {
                    if (pPrev) {
                        *pPrev = prev;
                    }
                    return static_cast<int>(slot);
                }
                if ((f & 0x40000000u) != 0) {
                    return -1;
                }
                prev = static_cast<int>(slot);
            }
            slot = (slot + 1) & mask;
        }
    }

    int DoInsertNoCheck(uint32_t nHash, bool bAllowRealloc) {
        if (bAllowRealloc && !m_bSizeLocked) {
            if ((m_nCount + 1) * 4 > m_table.m_nAllocationCount * 3) {
                DoRealloc(((m_nCount + 1) * 4) / 3);
            }
        }
        ++m_nCount;
        unsigned int nMask = static_cast<unsigned int>(m_table.m_nAllocationCount - 1);
        uint32_t nFlagsAndHash = (nHash & 0x3FFFFFFFu) | 0x40000000u;
        unsigned int nIdx = nHash & nMask;
        Entry_t* pTable = m_table.m_pMemory;
        uint32_t nExisting = pTable[nIdx].m_nFlagsAndHash;
        if (((nExisting & nMask) | static_cast<unsigned int>(static_cast<int>(nExisting) >> 31)) == nIdx) {
            nFlagsAndHash &= ~0x40000000u;
            BumpEntry(nIdx);
        } else if (static_cast<int>(nExisting) >= 0) {
            BumpEntry(nIdx);
        }
        pTable[nIdx].m_nFlagsAndHash = nFlagsAndHash;
        return static_cast<int>(nIdx);
    }

    int Insert(CKV3MemberNameHash key, int val) {
        uint32_t h = CKV3MemberNameHashFunctor()(key);
        int idx = DoLookupToken(key, h, nullptr);
        if (idx == -1) {
            idx = DoInsertNoCheck(h, true);
            Entry_t& dst = m_table.m_pMemory[idx];
            dst.m_KV.m_Key = key.m_nHashCode;
            dst.m_KV.m_Data = val;
        }
        return idx;
    }
};

void CKV3Table::RebuildHashTable() {
    if (!m_pHashTable) {
        m_pHashTable = reinterpret_cast<CKV3TableHashTable*>(new CUtlHashtable<uint32_t, int>(32));
    } else {
        m_pHashTable->RemoveAll();
    }

    int nCount = m_vecKeyHashes.Count();
    for (int i = 0; i < nCount; ++i) {
        reinterpret_cast<CKV3TableHashOps*>(m_pHashTable)->Insert(m_vecKeyHashes[i], i);
    }
}
