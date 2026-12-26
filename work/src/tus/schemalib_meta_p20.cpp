// src: schemalib SchemaMetadataList_t::HasMetadata (server.dll:0xbda590 / client.dll:0xbf6150, 99 B x 2, exact-refs).
// Separate TU matching Valve's schemalib split so CSchemaClassInfo::AllocateInstance does not assume same-TU alias invariance across HasMetadata().

#include "source2/schemalib_p20.h"

bool SchemaMetadataList_t::HasMetadata(const char* pszName) const {
    for (int32_t i = 0; i < m_nCount; ++i) {
        if (strcmp(m_pEntries[i].m_pszName, pszName) == 0) {
            return true;
        }
    }
    return false;
}
