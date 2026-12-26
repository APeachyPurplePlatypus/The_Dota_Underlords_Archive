// src: RTTI (.?AVCEconItemSchema@@); str "unknown" @ client.dll:0xd36aa8;
//      disasm client.dll:0x914820 (187 B), server.dll twins (x2).
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE

#include "source2/tier1_containers.h"

// src: client.dll:0x900439 signed 64-bit comparison on CUtlSymbolLarge keys in CUtlMap
inline bool operator<(const CUtlSymbolLarge& lhs, const CUtlSymbolLarge& rhs) {
    return reinterpret_cast<intptr_t>(lhs.m_pString) < reinterpret_cast<intptr_t>(rhs.m_pString);
}

#include "source2/econ_item_schema.h"

// src: econ_item_schema.h comment ("sound_materials" parser server.dll:0x9b2e70, node stride 0x40 => 0x28-byte elem)
class CEconSoundMaterialDefinition {
public:
    const char* GetName() const { return m_sName.m_pString ? m_sName.m_pString : "unknown"; }
    int32_t m_nValue;            // +0x00 (node +0x18)
    CUtlSymbolLarge m_sName;     // +0x08 (node +0x20)
    int32_t m_nReserved0;        // +0x10 guess: sound material field
    int32_t m_nReserved1;        // +0x14 guess: sound material field
    uint64_t m_unReserved2;      // +0x18 guess: sound material field
    uint64_t m_unReserved3;      // +0x20 guess: sound material field
};
static_assert(sizeof(CEconSoundMaterialDefinition) == 0x28, "CEconSoundMaterialDefinition size");

// src: guess - lookup in CEconItemSchema::m_mapSoundMaterials by name (client.dll:0x914820, 187 B)
static const CEconSoundMaterialDefinition* FindSoundMaterialByName(const CEconItemSchema& schema, const char* pszName) {
    FOR_EACH_MAP_FAST(schema.m_mapSoundMaterials, i) {
        if (strcmp(pszName, schema.m_mapSoundMaterials[i].GetName()) == 0) {
            return &schema.m_mapSoundMaterials[i];
        }
    }
    return nullptr;
}

// src: guess - returns sound material index matching pszName, or 0 (client.dll:0x914820, 187 B)
int GetSoundMaterialIndexByName(const CEconItemSchema& schema, const char* pszName) {
    const CEconSoundMaterialDefinition* pDef = FindSoundMaterialByName(schema, pszName);
    if (pDef) {
        return pDef->m_nValue;
    } else {
        return 0;
    }
}
