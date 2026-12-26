#pragma once
// src: public/tier1/utlsymbol.h, tier1/utlsymbol.cpp
//      host.dll:0x2a38c0, 0x2a3b20, 0x2a3c70, 0x2a3f10, 0x2a4070
//      imp:tier0.dll!V_stricmp_fast, imp:tier0.dll!_V_strnicmp_fast, imp:tier0.dll!_V_strncmp
// Reconstructed Source 2 header: tier1/utlsymbol.h (CUtlSymbolTable & CUtlSymbolHashtable).

#include "utlmemory.h"
#include "utlvector.h"
#include "generichash.h"
#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "../tier0_memalloc.h"
#include "../tier0_threadtools.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);                   // src: imp:tier0.dll!V_stricmp_fast
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int count);      // src: imp:tier0.dll!_V_strnicmp_fast
__declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int count);            // src: imp:tier0.dll!_V_strncmp
}

typedef uint16_t UtlSymId_t;
#define UTL_INVAL_SYMBOL ((UtlSymId_t)~0)

// src: public/tier1/utlsymbol.h (Source SDK 2013 form). The user-declared copy constructor is what makes a by-value
//      CUtlSymbol argument travel as a pointer to a temporary (server.dll:0xbd6fa0 -> String at 0xbe9550).
struct CUtlSymbol {
    UtlSymId_t m_Id;
    CUtlSymbol() : m_Id(UTL_INVAL_SYMBOL) {}
    CUtlSymbol(UtlSymId_t id) : m_Id(id) {}
    CUtlSymbol(const char* pStr);
    CUtlSymbol(CUtlSymbol const& sym) : m_Id(sym.m_Id) {}

    CUtlSymbol& operator=(CUtlSymbol const& src) {
        m_Id = src.m_Id;
        return *this;
    }
    bool operator==(CUtlSymbol const& src) const { return m_Id == src.m_Id; }
    bool operator==(const char* pStr) const;
    bool IsValid() const { return m_Id != UTL_INVAL_SYMBOL; }
    operator UtlSymId_t() const { return m_Id; }
    const char* String() const;

    // src: public/tier1/utlsymbol.h (Source SDK 2013)
    // Initializes the symbol table
    static void Initialize();
    // returns the current symbol table
    static class CUtlSymbolTableMT* CurrTable(); // src: client.dll:0xc0a2b0
    // The standard global symbol table
    static CUtlSymbolTableMT* s_pSymbolTable; // src: client.dll .data 0x112da58
};

// The tier1 symbol table (public SDK name; out-of-line members in tier1/utlsymbol.cpp: server.dll 0xbe8cd0 ctor,
// 0xbe8da0 dtor, 0xbe8ef0 / 0xbe8f40 AddString, 0xbe92b0 / 0xbe9410 Find, 0xbe9550 String). The 0x80-byte table whose
// inline destructor is server.dll:0x76b130 (allocator at +0x50) is a different class, see gameeventmanager.h.
class CUtlSymbolTable;

struct CUtlSymbolPoolBlock {
    uint64_t m_nUsed;
    char* m_pData;
};

class CUtlSymbolStringPool {
public:
    uint64_t m_nBlockIndexBitsAndMask; // +0x00 (+0x48 in table)
    int m_nBlockShift;                 // +0x08 (+0x50)
    int m_nBlockMask;                  // +0x0C (+0x54)
    int m_nBlockCount;                 // +0x10 (+0x58)
    CUtlSymbolPoolBlock* m_pBlocks;    // +0x18 (+0x60)
    int m_nBlockAllocCount;            // +0x20 (+0x68)
    int m_nBlockGrowSize;              // +0x24 (+0x6C)
    uint32_t m_nMinBlockSize;          // +0x28 (+0x70)
    uint32_t m_nPoolFlags;             // +0x2C (+0x74)

    ~CUtlSymbolStringPool(); // src: host.dll:0x2a4510
    uint32_t Alloc(unsigned int nSize); // src: server.dll:0xbed380 (public SDK CUtlMemoryBlockAllocator::Alloc)
    void Purge();            // src: host.dll:0x2a4c10

    char* GetString(uint32_t nHandle) const {
        int nBlock = (int)(nHandle >> m_nBlockShift);
        if (nBlock < 0 || nBlock >= m_nBlockCount)
            return nullptr;
        return m_pBlocks[nBlock].m_pData + (nHandle & m_nBlockMask);
    }
};
static_assert(sizeof(CUtlSymbolStringPool) == 0x30, "CUtlSymbolStringPool size mismatch");

struct CUtlSymbolHashBucket {
    uint32_t m_nFlagsAndHash; // bit 31 = empty (0x80000000), bit 30 = end of chain (0x40000000), bits 0..29 = hash
    int m_nKey;
};

struct CUtlSymbolOffsetFunctor {
    ptrdiff_t m_nTableOffset;

    CUtlSymbolOffsetFunctor() : m_nTableOffset(0) {}

    static CUtlSymbolTable* ResolveOwner(const CUtlSymbolOffsetFunctor* pSelf) {
        const char* pBase = reinterpret_cast<const char*>(pSelf);
        return reinterpret_cast<CUtlSymbolTable*>(const_cast<char*>(pBase + pSelf->m_nTableOffset));
    }

    CUtlSymbolTable* GetTable() const {
        return ResolveOwner(this);
    }
};

struct CUtlSymbolHashtable {
    CUtlMemory<CUtlSymbolHashBucket> m_table; // +0x00 (m_pMemory, m_nAllocationCount, m_nGrowSize)
    int m_nCount;                             // +0x10
    int m_nMinCapacity;                       // +0x14
    bool m_bNoRehash;                         // +0x18
    CUtlSymbolOffsetFunctor m_Eq;             // +0x20
    CUtlSymbolOffsetFunctor m_Hash;           // +0x28

    // src: public SDK ~CUtlHashtable() { RemoveAll(); } (the CUtlMemory member purges itself)
    ~CUtlSymbolHashtable() { RemoveAll(); }

    int DoLookup(int nKey, uint32_t nHash, int* pPrev); // src: host.dll:0x2a38c0
    void DoRealloc(int nNewSize);                       // src: server.dll:0x0aed40 (public SDK CUtlHashtable::DoRealloc)
    void BumpEntry(unsigned int idx);                   // src: server.dll:0x0aefc0 (public SDK CUtlHashtable::BumpEntry)

    // src: public SDK CUtlHashtable::DoInsertUnconstructed (inlined in server.dll:0xbe8f40)
    int DoInsertUnconstructed(uint32_t hash, bool allowGrow) {
        if (allowGrow && !m_bNoRehash) {
            if ((m_nCount + 1) * 4 > m_table.NumAllocated() * 3) {
                DoRealloc(((m_nCount + 1) * 4) / 3);
            }
        }
        ++m_nCount;
        unsigned int nMask = (unsigned int)(m_table.NumAllocated() - 1);
        uint32_t nFlagsAndHash = (hash & 0x3FFFFFFFu) | 0x40000000u;
        unsigned int idx = hash & nMask;
        CUtlSymbolHashBucket* pTable = m_table.Base();
        uint32_t nExisting = pTable[idx].m_nFlagsAndHash;
        if (((nExisting & nMask) | (unsigned int)((int)nExisting >> 31)) == idx) {
            nFlagsAndHash &= ~0x40000000u;
            BumpEntry(idx);
        } else if ((int)nExisting >= 0) {
            BumpEntry(idx);
        }
        pTable[idx].m_nFlagsAndHash = nFlagsAndHash;
        return (int)idx;
    }

    // src: public SDK CUtlHashtable::DoInsert (inlined in server.dll:0xbe8f40)
    int DoInsert(int nKey, uint32_t hash) {
        int h = DoLookup(nKey, hash, nullptr);
        if (h != -1) {
            return h;
        }
        h = DoInsertUnconstructed(hash, true);
        m_table.Base()[h].m_nKey = nKey;
        return h;
    }

    void RemoveAll() { // src: public SDK CUtlHashtable::RemoveAll
        if (m_nCount != 0) {
            int nRemain = m_nCount;
            CUtlSymbolHashBucket* pBuckets = m_table.Base();
            for (int i = m_table.NumAllocated() - 1; i >= 0; --i) {
                if ((int)pBuckets[i].m_nFlagsAndHash >= 0) {
                    pBuckets[i].m_nFlagsAndHash = 0x80000000u;
                    if (--nRemain == 0)
                        break;
                }
            }
            m_nCount = 0;
        }
    }
};
static_assert(sizeof(CUtlSymbolHashtable) == 0x30, "CUtlSymbolHashtable size mismatch");

// m_StringIndices is a plain CUtlVector of pool handles (public SDK: CUtlVector<MemBlockHandle_t>).
typedef CUtlMemory<uint32_t, int> CUtlSymbolMemoryU32;
typedef CUtlVector<uint32_t, CUtlMemory<uint32_t, int> > CUtlSymbolIndexVector;
static_assert(sizeof(CUtlSymbolIndexVector) == 0x18, "CUtlSymbolIndexVector size mismatch");

class CUtlSymbolTable {
public:
    CUtlSymbolHashtable m_Lookup;          // +0x00
    CUtlSymbolIndexVector m_StringIndices; // +0x30
    CUtlSymbolStringPool m_StringPool;     // +0x48
    bool m_bInsensitive;                   // +0x78

    CUtlSymbolTable(int growSize = 0, int initSize = 16, bool caseInsensitive = false); // src: server.dll:0xbe8cd0
    void RemoveAll(); // src: server.dll:0xbe94c0
    ~CUtlSymbolTable();                                               // src: host.dll:0x2a3b20
    const char* String(CUtlSymbol id) const;                               // src: server.dll:0xbe9550
    CUtlSymbol AddString(const char* pString);                             // src: host.dll:0x2a3c70
    CUtlSymbol AddString(const char* pString, int nLen);                   // src: host.dll:0x2a3cc0
    CUtlSymbol Find(const char* pString, int nLen, uint32_t nHash) const;  // src: host.dll:0x2a3f10
    CUtlSymbol Find(const char* pString) const;                            // src: host.dll:0x2a4070

    bool CompareKeys(int a, int b) const {
        const char* pA = m_StringPool.GetString(m_StringIndices.m_Memory.m_pMemory[a]);
        const char* pB = m_StringPool.GetString(m_StringIndices.m_Memory.m_pMemory[b]);
        if (m_bInsensitive) {
            return V_stricmp_fast(pA, pB) == 0;
        }
        return strcmp(pA, pB) == 0;
    }

    uint32_t HashString(const char* pString, int nLen) const {
        if (m_Lookup.m_Hash.GetTable()->m_bInsensitive) {
            return MurmurHash2LowerCase(pString, nLen, 0x31415926u);
        }
        return MurmurHash2(pString, nLen, 0x31415926u);
    }
};
static_assert(offsetof(CUtlSymbolTable, m_StringIndices) == 0x30, "m_StringIndices offset");
static_assert(offsetof(CUtlSymbolTable, m_StringPool) == 0x48, "m_StringPool offset");
static_assert(offsetof(CUtlSymbolTable, m_bInsensitive) == 0x78, "m_bInsensitive offset");

// src: public/tier1/utlsymbol.h CUtlSymbolTableMT (Source SDK 2013); the lock calls carry __FILE__ / __LINE__
//      (str "...\\src\\public\\tier1\\utlsymbol.h", lines 296 / 298 at client.dll:0xc0a687 / 0xc0a6e9); m_lock at +0x80,
//      sizeof 0x98 (operator new argument at client.dll:0xc0a2c6)
#define UTLSYMBOL_H_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlsymbol.h"
class CUtlSymbolTableMT : public CUtlSymbolTable {
public:
    CUtlSymbolTableMT(int growSize = 0, int initSize = 32, bool caseInsensitive = false)
        : CUtlSymbolTable(growSize, initSize, caseInsensitive) {}

    const char* String(CUtlSymbol id) const {
        m_lock.LockForRead(UTLSYMBOL_H_PATH, 296); // __FILE__, __LINE__
        const char* pszResult = CUtlSymbolTable::String(id);
        m_lock.UnlockRead(UTLSYMBOL_H_PATH, 298);
        return pszResult;
    }

private:
    mutable CThreadSpinRWLock m_lock; // +0x80
};
static_assert(sizeof(CUtlSymbolTableMT) == 0x98, "CUtlSymbolTableMT size mismatch");
