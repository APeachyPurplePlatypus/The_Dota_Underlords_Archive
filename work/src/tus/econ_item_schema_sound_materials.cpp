// The sound materials of the item schema, server.dll and client.dll.
// src: RTTI .?AVCEconItemSchema@@ (slots 50 and 52); str "sound_materials" and its parser server.dll:0x9b2e70; str "unknown"
//      client.dll:0xd36aa8. The method names are guesses.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <string.h>
#include "source2/econ_item_schema.h"

// src: the map's NewNode server.dll:0x9d3800, client.dll:0x92a8e0 (copies the members one by one, 0x28 bytes). guess: member names
class CEconSoundMaterialDefinition {
public:
    const char* GetName() const { return m_pszName ? m_pszName : "unknown"; }

    int32_t m_nID;               // +0x00
    const char* m_pszName;       // +0x08
    const char* m_pszStartSound; // +0x10
    const char* m_pszStopSound;  // +0x18
    void* m_pUnknown20;          // +0x20
};
static_assert(sizeof(CEconSoundMaterialDefinition) == 0x28, "CEconSoundMaterialDefinition size");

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
