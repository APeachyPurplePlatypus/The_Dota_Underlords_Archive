// src: guess - look up string token hash in uint32->int32 hashtable
//      (server.dll:0xb9f260 / client.dll:0xaee160, 158 B x2 = 316 B)
//      Provenance: imp:vstdlib.dll!RegisterStringToken, seed 0x31415926 (CUtlStringToken).
// Canonical recipe: area=tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <stdint.h>

extern uint32_t MurmurHash2LowerCase(const char* pszKey, uint32_t nSeed); // src: server.dll:0xbdf690 / client.dll:0xbf8b40
extern bool g_bRegisterStringTokenDebug; // src: server.dll:0x125b31c / client.dll:0x112d9a8
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszStr, bool bCaseSensitive, bool bStore); // src: imp:vstdlib.dll!RegisterStringToken

struct CStringTokenHashEntry {
    int32_t m_nHash;   // +0x00 (< 0 means empty/free)
    uint32_t m_nKey;   // +0x04
    int32_t m_nValue;  // +0x08
};
static_assert(sizeof(CStringTokenHashEntry) == 0x0c, "CStringTokenHashEntry size");

struct CStringTokenIntHashtable {
    CStringTokenHashEntry* m_pEntries; // +0x00
    uint32_t m_nCapacity;              // +0x08

    int32_t FindSlot(uint32_t nKey) const; // src: server.dll:0xb9d1a0 / client.dll:0xaebb80
};

class CStringTokenIntLookup {
public:
    uint64_t m_Reserved[0x5c];        // RULE-EXCEPTION: filler-member, opaque prefix before +0x2e0 hashtable
    CStringTokenIntHashtable m_Table; // +0x2e0

    int32_t FindByName(const char* pszName) const;
};

struct CUtlStringToken {
    uint32_t m_nHashCode;
    explicit CUtlStringToken(const char* pszKey) {
        if (pszKey && *pszKey) {
            m_nHashCode = MurmurHash2LowerCase(pszKey, 0x31415926u);
            if (g_bRegisterStringTokenDebug) {
                RegisterStringToken(m_nHashCode, pszKey, false, true);
            }
        } else {
            m_nHashCode = 0;
        }
    }
};

// src: guess - look up string token hash in hashtable returning value or -1
int32_t CStringTokenIntLookup::FindByName(const char* pszName) const {
    CUtlStringToken token(pszName);
    int32_t nSlot = m_Table.FindSlot(token.m_nHashCode);
    if (static_cast<uint32_t>(nSlot) < m_Table.m_nCapacity) {
        const CStringTokenHashEntry& entry = m_Table.m_pEntries[nSlot];
        if (entry.m_nHash >= 0) {
            return entry.m_nValue;
        }
    }
    return -1;
}
