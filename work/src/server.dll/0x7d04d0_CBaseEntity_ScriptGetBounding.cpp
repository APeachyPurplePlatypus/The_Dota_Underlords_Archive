// src: str "ScriptGetBoundingMins" / "GetBoundingMins" ("Get a vector containing min bounds, centered on object.") and
//      "ScriptGetBoundingMaxs" / "GetBoundingMaxs" ("Get a vector containing max bounds, centered on object."): the
//      CBaseEntity script description built by server.dll:0x427f2e binds these two bodies under those names.
// The bounds of the entity's collision property; an entity without one answers with its origin.
#include "../../include/source2/server_entities.h"

// server.dll:0x7d04d0 (73 B)
const Vector& CBaseEntity::ScriptGetBoundingMins()
{
    if (!GetCollisionProp())
        return m_pGameSceneNode->GetAbsOrigin();
    return GetCollisionProp()->m_vecMins;
}

// server.dll:0x7d0520 (73 B)
const Vector& CBaseEntity::ScriptGetBoundingMaxs()
{
    if (!GetCollisionProp())
        return m_pGameSceneNode->GetAbsOrigin();
    return GetCollisionProp()->m_vecMaxs;
}
