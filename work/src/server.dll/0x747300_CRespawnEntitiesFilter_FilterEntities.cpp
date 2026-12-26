// src: RTTI .?AVCRespawnEntitiesFilter@@ (vtable server.dll:0xef2d70 slot 1); str "GameConfigServerV001", stored to server.dll:0x12a88d0
//      by 0x84a040: slot 24 of that interface is CGameConfiguration's test for player, worldent, soundent and player_manager.
#include "source2/fieldtype.h"
#include "source2/game_config_dac.h"
#include "source2/server_entity_key_values.h"
#include "source2/spawn_group_entity_filter.h"

extern CBaseConfiguration* g_pGameConfiguration; // guess: name. src: server.dll:0x12a88d0, client.dll:0x1183018

static const uint32_t CLASSNAME_KEY = 0xc61b1c62u; // string token of "classname"

// server.dll:0x747300, client.dll:0x706440 (483 B)
void CRespawnEntitiesFilter::FilterEntities(void*, void*, const CUtlVector<const CEntityKeyValues*>* pSource,
                                            CUtlVector<const CEntityKeyValues*>* pResult) {
    if (!pSource) {
        return;
    }
    int nCount = pSource->Count();
    for (int i = 0; i < nCount; ++i) {
        const CEntityKeyValues* pKeyValues = (*pSource)[i];
        const CEntityKeyValues::KeyValueInfo_t& className = GetEntityKeyValue(const_cast<CEntityKeyValues*>(pKeyValues), CLASSNAME_KEY);
        if (className.m_nType == FIELD_CSTRING) {
            const char* pszClassName = static_cast<const char*>(className.m_pValue);
            if (*pszClassName && !g_pGameConfiguration->IsSpecialEntityClass(pszClassName)) {
                pResult->AddToTail(pKeyValues);
            }
        }
    }
}
