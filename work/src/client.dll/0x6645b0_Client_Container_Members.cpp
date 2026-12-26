// Out-of-line members of tier1 containers that the client's game objects own; bodies in the shared headers.
// guess: every element type whose class is not named below; sizes and destructors are those of the code.
#include "source2/econ_loot_list_definition.h"
#include "source2/tier1/utldict.h"
#include "source2/tier1/utlhashmap.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlstring.h"

// guess: name. The name of the key is hashed like a string of the public generichash.h (length, then MurmurHash3 with seed 1047).
struct StringKeyHash_t {
    uint32_t operator()(const CUtlString& sKey) const {
        const char* pszKey = sKey.Get();
        return MurmurHash3_32(pszKey, (int)strlen(pszKey), 1047);
    }
};
typedef CUtlHashMapLarge<CUtlString, CUtlVector<int>, CDefEquals<CUtlString>, StringKeyHash_t> NamedValuesMap_t;

// client.dll:0x6645b0 (map at +0x58 of the object of 0x64c46b)
template void NamedValuesMap_t::RehashNodesInBucket(int);

// client.dll:0x6a9470 (CDACClientSimulation +0xce8)
template CUtlHashMapLarge<int, CUtlString>::~CUtlHashMapLarge();

// guess: 64 bytes, a particle link at +0x20
struct ParticleElement_t { uint64_t m_Values[8]; };
// client.dll:0x664c60
template void CUtlHashMap<uint8_t, ParticleElement_t>::RehashNodesInBucket(int);

// client.dll:0x6b1270: dictionary of the loot lists (0xe0-byte nodes)
template void CUtlMap<const char*, CEconLootListDefinition, int>::CTree::Purge();

// guess: 0x48 bytes with six strings
struct SixStrings_t {
    CUtlString m_sText00;
    CUtlString m_sText08;
    CUtlString m_sText10;
    CUtlString m_sText18;
    CUtlString m_sText20;
    CUtlString m_sText28;
    uint64_t m_Values30[3];
};
// client.dll:0x663110
template CUtlVector<SixStrings_t>::~CUtlVector();
