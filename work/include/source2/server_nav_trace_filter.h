#pragma once
// src: public Source SDK game/server/nav_mesh.h (WalkThruFlags_t, IsEntityWalkable, CTraceFilterWalkableEntities);
//      RTTI (.?AVCTraceFilterWalkableEntities@@ in server.dll), ConVar nav_solid_props (server.dll:0x12917e0).

#include "source2/entity_instance_iter.h"
#include "source2/server_entities.h"
#include "source2/server_func_brush_ent.h"
#include "source2/trace_filter_simple.h"

extern ConVar nav_solid_props; // src: str; server.dll:0x12917e0

// public Source SDK game/server/nav_mesh.h
enum WalkThruFlags_t {
    WALK_THRU_PROP_DOORS = 0x1,
    WALK_THRU_FUNC_DOORS = 0x2,
    WALK_THRU_BREAKABLES = 0x4,
    WALK_THRU_TOGGLE_BRUSHES = 0x8,
};

// public Source SDK game/server/nav_mesh.cpp
inline bool IsEntityWalkable(CBaseEntity* pEntity, unsigned int flags) {
    if (pEntity->IsWorld())
        return false;
    if (pEntity->IsPlayer())
        return false;
    if (EntityClassMatches(pEntity->m_pEntity, "func_door*"))
        return (flags & WALK_THRU_FUNC_DOORS) ? true : false;
    if (EntityClassMatches(pEntity->m_pEntity, "prop_door*"))
        return (flags & WALK_THRU_PROP_DOORS) ? true : false;
    if (EntityClassMatches(pEntity->m_pEntity, "func_brush")) {
        CFuncBrush* pBrush = static_cast<CFuncBrush*>(pEntity);
        switch (pBrush->m_iSolidity) {
        case 2: // BRUSHSOLID_ALWAYS
            return false;
        case 1: // BRUSHSOLID_NEVER
            return true;
        case 0: // BRUSHSOLID_TOGGLE
            return (flags & WALK_THRU_TOGGLE_BRUSHES) ? true : false;
        }
    }
    if (EntityClassMatches(pEntity->m_pEntity, "func_breakable") && pEntity->m_iHealth && pEntity->m_takedamage == 2)
        return (flags & WALK_THRU_BREAKABLES) ? true : false;
    if (EntityClassMatches(pEntity->m_pEntity, "func_breakable_surf") && pEntity->m_takedamage == 2)
        return (flags & WALK_THRU_BREAKABLES) ? true : false;
    if (EntityClassMatches(pEntity->m_pEntity, "func_playerinfected_clip") == true)
        return true;
    if (nav_solid_props.GetBool() && EntityClassMatches(pEntity->m_pEntity, "prop_*"))
        return true;
    return false;
}

class CTraceFilterWalkableEntities : public CTraceFilterSimple {
public:
    bool ShouldHitEntity(CBaseEntity* pEntity) override; // src: server.dll:0xa010f0 (397 B)

    unsigned int m_flags; // +0x40
};
static_assert(offsetof(CTraceFilterWalkableEntities, m_flags) == 0x40, "CTraceFilterWalkableEntities::m_flags");
