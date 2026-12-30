// src: RTTI (.?AVCBaseEntity@@ slot 35 / +0x118, server.dll:0x3a4ef0, 794 B);
//      called from derived ApplySpawnKeyValues (e.g. server.dll:0x703aa1);
//      callees: CEntityKeyValues::HasKey (0xb38060), EntityKeyValueToInt (0x22dc00),
//      CEntityNameSearch::CEntityNameSearch (0xb1c9d0), CEntityNameSearch::Next (0xb2a500);
//      globals: g_NullEntityKeyValue (0x12be988), g_pScriptManager (0x12a9770).
// Reconstructed CBaseEntity::ApplySpawnKeyValues(const CEntityKeyValues* pKeyValues).
// Compiler: MSVC 14.29.30148 (`--profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"
#include "source2/server_entity_key_values.h"
#include "source2/server_entity_name_search.h"
#include "source2/appframework/iappsystem.h"

extern bool EntityKeyValueToInt(const CEntityKeyValues::KeyValueInfo_t* pValue, int32_t* pOut); // src: server.dll:0x22dc00

// src: server.dll:0x12a9770 (IAppSystem 0..10, ReloadScripts slot 11 @ 0x40da10, RegisterScriptScope slot 12 @ 0x3a51ed / 0x3bd631).
class IScriptManager : public IAppSystem {
public:
    virtual void ReloadScripts() = 0;                 // slot 11 (+0x58)
    virtual void RegisterScriptScope(void* pScope) = 0; // slot 12 (+0x60) guess: name
};
extern IScriptManager* g_pScriptManager; // src: server.dll:0x12a9770

static inline const CEntityKeyValues::KeyValueInfo_t& FindKeyValueConst(const CEntityKeyValues* pKV, uint32_t nKeyHash) {
    CEntityKeyValues* pMutable = const_cast<CEntityKeyValues*>(pKV);
    return GetEntityKeyValue(pMutable, nKeyHash);
}

static inline int32_t GetEntityKeyValueInt(const CEntityKeyValues* pKV, uint32_t nKeyHash, int32_t nDefault) {
    const CEntityKeyValues::KeyValueInfo_t& value = FindKeyValueConst(pKV, nKeyHash);
    int32_t nResult = nDefault;
    EntityKeyValueToInt(&value, &nResult);
    return nResult;
}

static inline const char* GetEntityKeyValueString(const CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) {
    const CEntityKeyValues::KeyValueInfo_t& value = FindKeyValueConst(pKV, nKeyHash);
    if (value.m_nType == 0x1e) {
        return static_cast<const char*>(value.m_pValue);
    }
    return pszDefault;
}

// server.dll:0x3a4ef0 (794 B)
void CBaseEntity::ApplySpawnKeyValues(const CEntityKeyValues* pKeyValues) {
    if (pKeyValues->HasKey(0x491f111bu) && GetEntityKeyValueInt(pKeyValues, 0x491f111bu, 0) != 0) {
        SetEffects(m_fEffects | 0x10);
    }
    if (pKeyValues->HasKey(0xb6db9ab3u) && GetEntityKeyValueInt(pKeyValues, 0xb6db9ab3u, 0) != 0) {
        SetEffects(m_fEffects | 0x40);
    }
    if (pKeyValues->HasKey(0x2d0cbd28u) && GetEntityKeyValueInt(pKeyValues, 0x2d0cbd28u, 0) != 0) {
        m_iEFlags |= static_cast<int32_t>(0x80000000u);
    }
    if (pKeyValues->HasKey(0x8b977b38u)) {
        const char* pszOwnerName = GetEntityKeyValueString(pKeyValues, 0x8b977b38u, nullptr);
        CBaseEntity* pOwner = FindEntityByName(nullptr, pszOwnerName, this, nullptr, nullptr);
        SetOwnerEntity(pOwner);
    }
    if (m_pEntityComponentList) {
        g_pScriptManager->RegisterScriptScope(m_pEntityComponentList);
    }
}
