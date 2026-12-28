// src: str "ScriptTransformPointWorldToEntity" / "TransformPointWorldToEntity" (registered at server.dll:0x42a44b),
//      str "ScriptTransformPointEntityToWorld" / "TransformPointEntityToWorld" (registered at server.dll:0x42a2b4)
#define GAME_DLL
#include "source2/server_entity_space.h"

// server.dll:0x4366e0 (276 B)
const Vector& ScriptTransformPointWorldToEntity(const CBaseEntity* pEntity, const Vector& vecPoint)
{
    static Vector s_vecResult;
    WorldToEntitySpace(pEntity, vecPoint, &s_vecResult);
    return s_vecResult;
}

// server.dll:0x436800 (276 B)
const Vector& ScriptTransformPointEntityToWorld(const CBaseEntity* pEntity, const Vector& vecPoint)
{
    static Vector s_vecResult;
    EntityToWorldSpace(pEntity, vecPoint, &s_vecResult);
    return s_vecResult;
}
