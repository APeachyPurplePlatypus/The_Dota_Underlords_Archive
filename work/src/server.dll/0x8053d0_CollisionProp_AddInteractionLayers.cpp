// The interaction layers of the collision attribute from the key values "interactas", "interactwith" and "interactexclude".
// src: called by CBaseModelEntity::Spawn (server.dll:0x703ac5); warning "invalid interact-as attribute %s" of the layer lookup.
#define GAME_DLL
#include "source2/server_entity_key_values.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/interfaces/ivphysics2.h"

extern IVPhysics2* g_pPhysics2; // src: server.dll:0x1254548

inline const char* GetEntityKeyValueString(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(pKV, nKeyHash);
    return value.m_nType == FIELD_CSTRING ? static_cast<const char*>(value.m_pValue) : nullptr;
}

// guess: name
inline uint64_t GetInteractionLayers(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    return g_pPhysics2->GetInteractionLayerByName(GetEntityKeyValueString(pKV, nKeyHash));
}

// server.dll:0x8053d0 (717 B) guess: name
void CollisionProp_AddInteractionLayers(CCollisionProperty* pCollision, CEntityKeyValues* pKeyValues) {
    uint64_t nInteractsAs = GetInteractionLayers(pKeyValues, 0x42c02babu);      // "interactas"
    uint64_t nInteractsWith = GetInteractionLayers(pKeyValues, 0xf25cda70u);    // "interactwith"
    uint64_t nInteractsExclude = GetInteractionLayers(pKeyValues, 0x76920b76u); // "interactexclude"
    if (!(nInteractsExclude | nInteractsWith | nInteractsAs))
        return;

    CCollisionAttributeChange change(pCollision);
    VPhysicsCollisionAttribute_t& attribute = change.Attribute();
    bool bChanged = false;
    if (nInteractsAs & ~attribute.m_nInteractsAs.m_Value) {
        attribute.m_nInteractsAs.m_Value |= nInteractsAs;
        bChanged = true;
    }
    if (nInteractsWith & ~attribute.m_nInteractsWith.m_Value) {
        attribute.m_nInteractsWith.m_Value |= nInteractsWith;
        bChanged = true;
    }
    if (nInteractsExclude & ~attribute.m_nInteractsExclude.m_Value) {
        attribute.m_nInteractsExclude.m_Value |= nInteractsExclude;
        bChanged = true;
    }
    if (bChanged)
        CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
}
