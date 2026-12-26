#pragma once
// tier1 CUtlSymbolTableLarge - shared declaration (i13, 2026-11-28).
// src: public tier1/utlsymbollarge.h (Source 2: AddString(const char*) forwards to AddString(pString, nLength) with
//      strlen of a non-null string); callee server.dll 0x9da4b0 (86 B head: null / non-positive length / empty string
//      -> invalid symbol, else find-or-insert), the econ definitions intern every string into the table at
//      server.dll 0x12bdab8 through it (IEconTool ctor 0x9c1b40, IEconTool::BInitFromKV 0x9c1c60, CEconItemSchema tool
//      factory 0x9adfb0).
// guess: the SDK has CUtlSymbolTableLargeBase<TreeType, bCaseInsensitive> and a CUtlSymbolTableLarge typedef; the econ table is its
//        case-insensitive form without a lock, kept as a plain class because recorded callers name AddString on it.
// CUtlSymbolLarge itself comes from tier1_containers.h (i8's section).
#include <stddef.h>
#include <string.h>

#include "../tier1_containers.h"
#include "memblockallocator.h"
#include "utlvector.h"

typedef int UtlSymLargeId_t;

class CUtlSymbolTableLarge;

// The hash table's functors find their table through an offset the constructor stores (same form as utlsymbol.h).
struct UtlSymTableLargeOwnerOffset {
    ptrdiff_t m_nOwnerOffset = 0;

    void SetOwner(const CUtlSymbolTableLarge* pOwner) {
        m_nOwnerOffset = reinterpret_cast<const char*>(pOwner) - reinterpret_cast<const char*>(this);
    }

    const CUtlSymbolTableLarge* GetTable() const {
        const char* pBase = reinterpret_cast<const char*>(this);
        return reinterpret_cast<const CUtlSymbolTableLarge*>(pBase + m_nOwnerOffset);
    }
};

struct UtlSymTableLargeEqualFunctor : UtlSymTableLargeOwnerOffset {
    bool operator()(const UtlSymLargeId_t& a, const UtlSymLargeId_t& b) const;
};

// public SDK tier1/utlhashtable.h CUtlHashtable<UtlSymLargeId_t, empty_t, ...> (flag bits: 31 free, 30 last of the chain)
class CUtlSymbolLargeHashtable {
public:
    struct empty_t {};
    struct Entry_t {
        uint32_t m_nFlagsAndHash;
        UtlSymLargeId_t m_Key;

        uint32_t IdealIndex(uint32_t nMask) const { return (m_nFlagsAndHash & nMask) | (uint32_t)((int32_t)m_nFlagsAndHash >> 31); }
        bool IsValid() const { return (int32_t)m_nFlagsAndHash >= 0; }
        void MarkInvalid() { m_nFlagsAndHash = 0x80000000u; }
    };

    // NOT PROVEN: this form does not give the shipped code. client.dll:0x83d4c2 and server.dll:0xb1c3b1 read the count again for the
    // loop, our compiler knows that it is 0 and drops the loop. Open question in work/notes/utlsymbollarge-constructor-open.md.
    explicit CUtlSymbolLargeHashtable(int nMinSize = 32) : m_nUsed(0), m_nMinSize(nMinSize), m_bSizeLocked(false) {
        for (int i = 0; i < m_table.NumAllocated(); ++i)
            m_table[i].MarkInvalid();
    }

    template <typename KeyParamT, typename EqualT>
    int DoLookup(const KeyParamT& key, uint32_t nHash, const EqualT& equal) const {
        if (m_nUsed == 0)
            return -1;
        const uint32_t nMask = (uint32_t)(m_table.NumAllocated() - 1);
        const Entry_t* pTable = m_table.Base();
        const uint32_t nIdeal = nHash & nMask;
        if (pTable[nIdeal].IdealIndex(nMask) != nIdeal)
            return -1;
        uint32_t i = nIdeal;
        while (true) {
            const Entry_t& entry = pTable[i];
            if (entry.IdealIndex(nMask) == nIdeal) {
                if (((entry.m_nFlagsAndHash ^ nHash) & 0x3FFFFFFFu) == 0 && equal(entry.m_Key, key))
                    return (int)i;
                if (entry.m_nFlagsAndHash & 0x40000000u)
                    return -1;
            }
            i = (i + 1) & nMask;
        }
    }

    // guess: the unread second argument is the empty value of the set form (the caller server.dll:0x9da653 leaves it unset)
    int DoInsert(UtlSymLargeId_t key, empty_t value, uint32_t nHash); // server.dll:0x9da2c0 / client.dll:0x930850
    int DoInsertUnconstructed(uint32_t nHash) {
        if (!m_bSizeLocked) {
            if ((m_nUsed + 1) * 4 > m_table.NumAllocated() * 3)
                DoRealloc(((m_nUsed + 1) * 4) / 3);
        }
        ++m_nUsed;
        uint32_t nFlagsAndHash = (nHash & 0x3FFFFFFFu) | 0x40000000u;
        const uint32_t nMask = (uint32_t)(m_table.NumAllocated() - 1);
        const uint32_t nIdeal = nHash & nMask;
        Entry_t* pTable = m_table.Base();
        if (pTable[nIdeal].IdealIndex(nMask) == nIdeal) {
            nFlagsAndHash &= ~0x40000000u;
            BumpEntry(nIdeal);
        } else if (pTable[nIdeal].IsValid()) {
            BumpEntry(nIdeal);
        }
        pTable[nIdeal].m_nFlagsAndHash = nFlagsAndHash;
        return (int)nIdeal;
    }
    void DoRealloc(int nSize);      // server.dll:0xaed40
    void BumpEntry(uint32_t nIndex); // server.dll:0xaefc0

    CUtlMemory<Entry_t> m_table;         // +0x00
    int m_nUsed;                         // +0x10
    int m_nMinSize;                      // +0x14
    bool m_bSizeLocked;                  // +0x18
    UtlSymTableLargeEqualFunctor m_eq;   // +0x20
    UtlSymTableLargeOwnerOffset m_hash;  // +0x28
};
static_assert(sizeof(CUtlSymbolLargeHashtable) == 0x30, "CUtlSymbolLargeHashtable size");

class CUtlSymbolTableLarge {
public:
    // The stores of client.dll:0x83d4c2..0x83d55d; NOT PROVEN, see the constructor of CUtlSymbolLargeHashtable.
    CUtlSymbolTableLarge() : m_MemBlockAllocator(8, 2048) {
        m_HashTable.m_eq.SetOwner(this);
        m_HashTable.m_hash.SetOwner(this);
    }
    ~CUtlSymbolTableLarge(); // server.dll:0x76b130, client.dll:0x71d650

    // Finds and/or creates a symbol based on the string
    CUtlSymbolLarge AddString(const char* pString, int nLength); // src: server.dll:0x9da4b0
    CUtlSymbolLarge AddString(const char* pString) { return AddString(pString, pString ? (int)strlen(pString) : 0); }
    CUtlSymbolLarge Find(const char* pString, int nLength) const; // server.dll:0x9da160 / client.dll:0x9306f0

    const char* String(UtlSymLargeId_t id) const { return static_cast<const char*>(m_MemBlockAllocator.GetBlock(m_MemBlocks[id])); }

private:
    CUtlSymbolLargeHashtable m_HashTable;         // +0x00
    CUtlVector<MemBlockHandle_t> m_MemBlocks;     // +0x30
    uint8_t m_Mutex;                              // +0x48 guess: the empty CThreadNullMutex
    CUtlMemoryBlockAllocator m_MemBlockAllocator; // +0x50
};
static_assert(sizeof(CUtlSymbolTableLarge) == 0x80, "CUtlSymbolTableLarge size");
