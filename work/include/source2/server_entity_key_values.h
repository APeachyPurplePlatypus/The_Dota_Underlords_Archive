#pragma once
// Typed reads of the key values an entity is spawned with, as Spawn (slot 7) of the server classes expands them.
// guess: names. The client module's copy is in client_info_visibility_box.h (client.dll:0x28bec4..0x28bf4c); the two modules have
// their own default value and conversion function.
#include "source2/server_entities.h"

extern const CEntityKeyValues::KeyValueInfo_t g_NullEntityKeyValue;                           // src: server.dll:0x12be988
extern bool EntityKeyValueToBool(const CEntityKeyValues::KeyValueInfo_t* pValue, bool* pOut); // src: server.dll:0x22d930

inline int FindEntityKeyValue(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    for (int i = 0; i < pKV->m_Keys.Count(); ++i) {
        if (pKV->m_Keys[i] == nKeyHash) {
            return i;
        }
    }
    return -1;
}

inline const CEntityKeyValues::KeyValueInfo_t& GetEntityKeyValue(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    int nIndex = FindEntityKeyValue(pKV, nKeyHash);
    return (nIndex >= 0) ? pKV->m_Values[nIndex] : g_NullEntityKeyValue;
}

inline bool GetEntityKeyValueBool(CEntityKeyValues* pKV, uint32_t nKeyHash, bool bDefault) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(pKV, nKeyHash);
    bool bValue;
    if (value.m_nType != 0 && EntityKeyValueToBool(&value, &bValue)) {
        return bValue;
    }
    return bDefault;
}
