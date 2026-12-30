// src: RTTI .?AVCPhysPropEntitySpawnFilter@@ (vtable client.dll:0xe91810 slot 1);
//      str "prop_physics_clientside", "prop_physics_multiplayer", "prop_physics"
#include <string.h>

#include "source2/client_info_visibility_box.h"
#include "source2/fieldtype.h"
#include "source2/spawn_group_entity_filter.h"

static const uint32_t CLASSNAME_KEY = 0xc61b1c62u; // string token of "classname"

// client.dll:0x875680 (515 B)
void CPhysPropEntitySpawnFilter::FilterEntities(void*, void*, const CUtlVector<const CEntityKeyValues*>* pSource,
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
            if (*pszClassName &&
                (strcmp(pszClassName, "prop_physics_clientside") == 0 ||
                 strcmp(pszClassName, "prop_physics_multiplayer") == 0 ||
                 strcmp(pszClassName, "prop_physics") == 0)) {
                pResult->AddToTail(pKeyValues);
            }
        }
    }
}
