// src: RTTI (.?AVCFuncWall@@ in server.dll, slot 7 = Spawn);
//      public Source SDK game/server/func_wall.cpp (CFuncWall::Spawn).
#define GAME_DLL
#include "source2/server_func_wall_toggle.h"
#include "source2/server_entity_key_values.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/fieldtype.h"

static inline const char* GetEntityKeyValueString(const CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(const_cast<CEntityKeyValues*>(pKV), nKeyHash);
    if (value.m_nType == FIELD_CSTRING) {
        const char* pszVal = static_cast<const char*>(value.m_pValue);
        if (pszVal && pszVal[0] != '\0') {
            return pszVal;
        }
    }
    return pszDefault;
}

// server.dll:0x7f5d80 (420 B)
void CFuncWall::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseEntity::Spawn(pKeyValues);
    const char* pszSafePath = GetEntityKeyValueString(pKeyValues, 0xc8bfbc06u, "");
    const char* pszModel = pszSafePath;
    if (!pszSafePath) {
        pszSafePath = "";
    }
    SetModel(*pszSafePath ? pszModel : "");
    FuncWallToggleDetail::BaseModelEntityApplySpawnKeyValues(this, pKeyValues);
    if (!m_pEntity->m_name && (!m_pGameSceneNode->m_pParent || !m_pGameSceneNode->m_pParent->m_pOwner)) {
        CollisionProp_AddInteractsAs(&m_Collision, COLLISION_INTERACTS_SOLID_BRUSH);
    }
    CreateVPhysics();
}
