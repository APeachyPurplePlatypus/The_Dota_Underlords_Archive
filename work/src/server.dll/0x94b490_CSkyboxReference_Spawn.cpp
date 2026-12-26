// src: RTTI (.?AVCSkyboxReference@@ in server.dll);
//      schema (work/schemas/server.dll.json: CSkyboxReference 0x448, m_worldGroupId +0x440, m_hSkyCamera +0x444, base CBaseEntity 0x440);
//      imp:vstdlib.dll!RegisterStringToken;
//      reuses work/include/source2/server_entity_key_values.h read-only;
//      callees (server.dll:0x7d94a0 CBaseEntity::Spawn, server.dll:0xbdf690 MurmurHash2LowerCase).
// Reconstructed Source 2 server CSkyboxReference::Spawn (server.dll:0x94b490, 242 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entity_key_values.h"

extern uint32_t MurmurHash2LowerCase(const char* pszString, uint32_t nSeed); // src: server.dll:0xbdf690
extern bool g_bRegisterStringTokens;                                          // src: server.dll:0x125b31c
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszString, int32_t nFlags, bool bAdd);

class CSkyboxReference : public CBaseEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;

    CUtlStringToken m_worldGroupId; // +0x440
    CBaseHandle m_hSkyCamera;       // +0x444
};
static_assert(offsetof(CSkyboxReference, m_worldGroupId) == 0x440, "CSkyboxReference::m_worldGroupId");
static_assert(sizeof(CSkyboxReference) == 0x448, "CSkyboxReference size");

static inline const char* GetEntityKeyValueString(const CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault = nullptr) {
    const CEntityKeyValues::KeyValueInfo_t& kv = GetEntityKeyValue(const_cast<CEntityKeyValues*>(pKV), nKeyHash);
    if (kv.m_nType == 30) {
        return static_cast<const char*>(kv.m_pValue);
    }
    return pszDefault;
}

static inline CUtlStringToken MakeStringToken(const char* pszString) {
    CUtlStringToken tok;
    if (pszString && pszString[0] != '\0') {
        uint32_t nHash = MurmurHash2LowerCase(pszString, 0x31415926u);
        if (g_bRegisterStringTokens) {
            RegisterStringToken(nHash, pszString, 0, true);
        }
        tok.m_nHashCode = nHash;
    } else {
        tok.m_nHashCode = 0;
    }
    return tok;
}

// server.dll:0x94b490 (242 B)
void CSkyboxReference::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseEntity::Spawn(pKeyValues);
    m_worldGroupId = MakeStringToken(GetEntityKeyValueString(pKeyValues, 0xf44b4cfdu));
}
