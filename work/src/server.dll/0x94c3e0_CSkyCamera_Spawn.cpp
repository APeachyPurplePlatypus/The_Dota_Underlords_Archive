// src: RTTI (.?AVCSkyCamera@@ in server.dll, vtable slot 7 Spawn);
//      schema (work/schemas/server.dll.json: CSkyCamera sizeof 1240, m_skyboxData +0x440, m_skyboxSlotToken +0x4c8);
//      imp:vstdlib.dll!RegisterStringToken;
//      callees (server.dll:0x7d94a0 CBaseEntity::Spawn, server.dll:0x0b4970 operator!=,
//               server.dll:0x790a00 IsSpawnGroupUnflagged, server.dll:0xbdf690 MurmurHash2LowerCase).
// Reconstructed Source 2 server CSkyCamera::Spawn (server.dll:0x94c3e0, 415 B).

#include "source2/sky_camera_g13.h"
#include "source2/server_entity_key_values.h"

extern bool IsSpawnGroupUnflagged(uint32_t hSpawnGroup);  // src: server.dll:0x790a00
extern uint32_t MurmurHash2LowerCase(const char* pszString, uint32_t nSeed); // src: server.dll:0xbdf690
extern bool g_bRegisterStringTokens;                                         // src: server.dll:0x125b31c
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszString, int32_t nFlags, bool bAdd);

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

// src: Source 2 CNetworkVar::Set pattern (networkvar.h); notifies outer holder before storing on change
static inline void SetSkyboxOrigin(Vector* pOrigin, const Vector& val) {
    if (*pOrigin != val) {
        NetworkVarStateChanged<sky3dparams_t>(pOrigin, offsetof(sky3dparams_t, origin), ChangeAccessorFieldPathIndex_t());
        *pOrigin = val;
    }
}

static inline void SetSkyboxSlotToken(uint32_t* pToken, const uint32_t& val) {
    if (val != *pToken) {
        NetworkVarStateChanged<CSkyCamera>(pToken, offsetof(CSkyCamera, m_skyboxSlotToken), ChangeAccessorFieldPathIndex_t());
        *pToken = val;
    }
}

// server.dll:0x94c3e0 (415 B)
void CSkyCamera::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseEntity::Spawn(pKeyValues);

    SetSkyboxOrigin(&m_skyboxData.origin, m_pGameSceneNode->m_vecOrigin.m_vecValue);

    uint32_t hSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0;
    if (IsSpawnGroupUnflagged(hSpawnGroup)) {
        CUtlStringToken tok = MakeStringToken(GetEntityKeyValueString(pKeyValues, 0xb2f4b599u));
        SetSkyboxSlotToken(&m_skyboxSlotToken, tok.m_nHashCode);
    }
}
