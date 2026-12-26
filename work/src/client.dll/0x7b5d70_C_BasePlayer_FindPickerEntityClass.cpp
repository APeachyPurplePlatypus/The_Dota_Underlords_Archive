// src: public SDK game/server/player.cpp FindPickerEntityClass and entitylist.cpp CGlobalEntityList::FindEntityClassNearestFacing;
//      str "NULL entity in global entity list!\n", "worldent", "soundent"; vtable client.dll:0xe60fb0 slot 415
#include <string.h>

#include "../../include/source2/client_entity_index_lookup.h"
#include "../../include/source2/mathlib/vector_inlines.h"

__declspec(dllimport) void DevWarning(const char* pMsg, ...); // tier0

// The string compare that stands in line here. guess: name
static inline bool NamesMatch(const char* pszName, const char* pszOther) { return strcmp(pszName, pszOther) == 0; }

static inline bool FClassnameIs(const C_BaseEntity* pEntity, const char* pszClassname) {
    return NamesMatch(pEntity->m_pEntity->GetClassname(), pszClassname);
}

static inline bool IsPointSized(C_BaseEntity* pEntity) {
    return !pEntity->GetCollisionProp() || pEntity->GetCollisionProp()->m_flRadius == 0.0f;
}

static inline C_BaseEntity* FindEntityClassNearestFacing(const Vector& origin, const Vector& facing, float threshold, const char* classname) {
    float bestDot = threshold;
    C_BaseEntity* best_ent = nullptr;

    for (const CEntityIdentity* pInfo = g_pClientEntitySystem->m_EntityList.m_pFirstActiveEntity; pInfo; pInfo = pInfo->m_pNext) {
        C_BaseEntity* ent = reinterpret_cast<C_BaseEntity*>(pInfo->m_pInstance);
        if (!ent) {
            DevWarning("NULL entity in global entity list!\n");
            continue;
        }

        // FIXME: why is this skipping pointsize entities?
        if (IsPointSized(ent))
            continue;

        // Make vector to entity
        Vector to_ent = ent->m_pGameSceneNode->GetAbsOrigin() - origin;
        VectorNormalize(to_ent);
        float dot = DotProduct(facing, to_ent);
        if (dot <= bestDot)
            continue;

        // Ignore if wrong class
        if (!FClassnameIs(ent, classname))
            continue;

        // Ignore if worldspawn
        if (!FClassnameIs(ent, "worldent") && !FClassnameIs(ent, "soundent")) {
            bestDot = dot;
            best_ent = ent;
        }
    }
    return best_ent;
}

// client.dll:0x7b5d70 (619 B)
C_BaseEntity* C_BasePlayer::FindPickerEntityClass(const char* pszClassname) {
    // First try to trace a hull to an entity
    C_BaseEntity* pEntity = FindEntityClassForward(pszClassname);

    // If that fails just look for the nearest facing entity
    if (!pEntity) {
        Vector forward;
        Vector origin;
        ComputeEyeDirection(&forward, nullptr, nullptr);
        origin = WorldSpaceCenterV();
        pEntity = FindEntityClassNearestFacing(origin, forward, 0.95f, pszClassname);
    }
    return pEntity;
}
