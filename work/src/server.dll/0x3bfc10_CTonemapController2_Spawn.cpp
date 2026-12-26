// src: RTTI .?AVCTonemapController2@@ slot 7 (Spawn).
#include "include/w166_tonemap_controller2.h"
#include "source2/server_entity_key_values.h"

// server.dll:0x3bfc10 (189 B)
void CTonemapController2::Spawn(const CEntityKeyValues* pKeyValues) {
    CEntityKeyValues* pKV = const_cast<CEntityKeyValues*>(pKeyValues); // the vectors' element reads have no const form
    CBaseEntity::Spawn(pKV);
    m_bMaster = GetEntityKeyValueBool(pKV, 0xfa29cf3d, false);
}
