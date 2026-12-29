// The sound materials of the item schema, server.dll and client.dll.
// src: RTTI .?AVCEconItemSchema@@ (slots 50 and 52); str "sound_materials" and its parser server.dll:0x9b2e70; str "unknown"
//      client.dll:0xd36aa8. The method names are guesses.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <string.h>
#include "source2/econ_item_schema.h"
#include "source2/econ_schema_map_elements.h"

static const CEconSoundMaterialDefinition* FindSoundMaterialByName(const CEconItemSchema& schema, const char* pszName) {
    FOR_EACH_MAP_FAST(schema.m_mapSoundMaterials, i) {
        if (strcmp(pszName, schema.m_mapSoundMaterials[i].GetName()) == 0)
            return &schema.m_mapSoundMaterials[i];
    }
    return nullptr;
}

// server.dll:0x9bc140, client.dll:0x914820 (187 B)
int CEconItemSchema::GetSoundMaterialIDByName(const char* pszName) const {
    const CEconSoundMaterialDefinition* pMaterial = FindSoundMaterialByName(*this, pszName);
    if (pMaterial)
        return pMaterial->m_nID;
    return 0;
}

// server.dll:0x9bc200, client.dll:0x9148e0 (282 B)
int CEconItemSchema::GetSoundMaterialIDByIndex(int nIndex) const {
    FOR_EACH_MAP(m_mapSoundMaterials, i) {
        if (--nIndex < 0)
            return m_mapSoundMaterials[i].m_nID;
    }
    return -1;
}
