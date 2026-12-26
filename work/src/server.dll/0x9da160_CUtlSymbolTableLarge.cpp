// src: public tier1/utlsymbollarge.h and tier1/utlhashtable.h; imp:tier0.dll!V_stricmp_fast; the seed 0x31415926 of the SDK's hash
//      functor. The econ symbol table: AddString (server.dll:0x9da4b0) is its writer.
#include "source2/tier1/utlsymbollarge.h"
#include "source2/tier1/generichash.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

struct UtlSymTableLargeAltKey {
    const CUtlSymbolTableLarge* m_pTable;
    const char* m_pString;
    int m_nLength;
};

struct UtlSymTableLargeAltEqualFunctor {
    bool operator()(const UtlSymLargeId_t& a, const UtlSymTableLargeAltKey& b) const {
        return V_stricmp_fast(b.m_pString, b.m_pTable->String(a)) == 0;
    }
};

// server.dll:0x9da160, client.dll:0x9306f0 (340 B)
CUtlSymbolLarge CUtlSymbolTableLarge::Find(const char* pString, int nLength) const {
    UtlSymTableLargeAltKey key = {this, pString, nLength};
    int h = m_HashTable.DoLookup(key, MurmurHash2LowerCase(pString, nLength, 0x31415926), UtlSymTableLargeAltEqualFunctor());
    if (h == -1)
        return CUtlSymbolLarge();
    UtlSymLargeId_t id = m_HashTable.m_table.Base()[h].m_Key;
    if (id < 0)
        return CUtlSymbolLarge();
    return CUtlSymbolLarge(String(id));
}
