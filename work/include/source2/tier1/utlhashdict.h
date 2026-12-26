#pragma once
// Public Source SDK tier1/utlhashdict.h: a string-keyed dictionary on top of CUtlHash. Declaration subset.
// src: server.dll:0x1f30a0, 0x1f3230 (destructors: the copied strings are freed, then the table)

#include <string.h>

#include "../tier0_memalloc.h"
#include "utlhash.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
uint32_t MurmurHash2(const char* pszStr, uint32_t nSeed);          // src: host.dll:0x2a17a0 is the overload with a length
uint32_t MurmurHash2LowerCase(const char* pszStr, uint32_t nSeed); // src: server.dll:0xbdf690, client.dll:0xbf8b40

template <typename T, bool bCaseInsensitive = true, bool bDupeStrings = true>
class CUtlHashDict {
public:
    ~CUtlHashDict() { Purge(); }

    void Purge() {
        if (bDupeStrings) {
            for (UtlHashHandle_t i = m_table.GetFirstHandle(); i != m_table.InvalidHandle(); i = m_table.GetNextHandle(i)) {
                g_pMemAlloc->Free(const_cast<char*>(m_table[i].m_pszSymbol));
            }
        }
        m_table.Purge();
        m_nUsed = 0;
    }

    // src: server.dll:0x1f33b0, client.dll:0x6abe40 (without data), server.dll:0x1f4da0, 0x1f4fe0 (with data)
    UtlHashHandle_t Insert(const char* pString) {
        Entry_t entry = {bDupeStrings ? DupString(pString) : pString};
        return InsertEntry(entry);
    }

    UtlHashHandle_t Insert(const char* pString, const T& data) {
        Entry_t entry = {bDupeStrings ? DupString(pString) : pString, data};
        return InsertEntry(entry);
    }

    UtlHashHandle_t Find(const char* pString) const {
        if (pString) {
            Entry_t entry;
            entry.m_pszSymbol = pString;
            return m_table.Find(entry);
        }
        return InvalidIndex();
    }

    static UtlHashHandle_t InvalidIndex() { return Table_t::InvalidHandle(); }

    T& operator[](UtlHashHandle_t index) { return m_table[index].m_Data; }
    const T& operator[](UtlHashHandle_t index) const { return m_table[index].m_Data; }

    struct Entry_t {
        const char* m_pszSymbol;
        T m_Data;
    };

    struct CCompare {
        bool operator()(const Entry_t& entry1, const Entry_t& entry2) const {
            return !(bCaseInsensitive ? V_stricmp_fast(entry1.m_pszSymbol, entry2.m_pszSymbol) : strcmp(entry1.m_pszSymbol, entry2.m_pszSymbol));
        }
    };
    struct CHash {
        unsigned int operator()(const Entry_t& entry) const {
            enum { STRING_HASH_SEED = 0x3501a674 };
            return bCaseInsensitive ? MurmurHash2LowerCase(entry.m_pszSymbol, STRING_HASH_SEED) : MurmurHash2(entry.m_pszSymbol, STRING_HASH_SEED);
        }
    };

    typedef CUtlHash<Entry_t, CCompare, CHash> Table_t;

protected:
    static const char* DupString(const char* pszString) {
        if (!pszString)
            return nullptr;
        const int nLength = static_cast<int>(strlen(pszString));
        const size_t nAllocationSize = static_cast<size_t>(nLength) + 1;
        char* pszCopy = static_cast<char*>(g_pMemAlloc->Alloc(nAllocationSize));
        strcpy(pszCopy, pszString);
        return pszCopy;
    }

    UtlHashHandle_t InsertEntry(const Entry_t& entry) {
        bool bInserted;
        const UtlHashHandle_t h = m_table.Insert(entry, &bInserted);
        if (bInserted) {
            ++m_nUsed;
        } else if (bDupeStrings) {
            g_pMemAlloc->Free(const_cast<char*>(entry.m_pszSymbol));
        }
        return h;
    }

    Table_t m_table; // +0x00
    int m_nUsed;     // +0x20 guess: name
};
static_assert(sizeof(CUtlHashDict<void*>) == 0x28, "CUtlHashDict size");
