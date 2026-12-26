// src: RTTI .?AVCCommentaryViewPosition@@ vtable slot 7; str "materials/sprites/redglow1.vmat"; public Source SDK game/server/commentarysystem.cpp
//      (CCommentaryViewPosition::Spawn).
#include "source2/server_commentary_view_position.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/interfaces/iresourcesystem.h"
#include "source2/server_entity_motion.h"
#include "source2/tier1/resourcename.h"

// public Source SDK const.h
enum { EF_NOSHADOW = 0x010 };
enum { MOVETYPE_NONE = 0 };
enum { MOVECOLLIDE_DEFAULT = 0 };

void CollisionProp_DisableCollision(CCollisionProperty* pProp); // server.dll:0x804900

// guess: name. The load form of client.dll:0x8b6a90
static inline ResourceHandle_t LoadMaterialResource(IResourceSystem* pResourceSystem, const CResourceName& name) {
    if (!name.IsEmpty() && name.IsType(RESOURCE_TYPE_MATERIAL)) {
        return pResourceSystem->FindOrRegisterResourceByName(name, true);
    }
    return nullptr;
}

void CCommentaryViewPosition::Spawn(const CEntityKeyValues* pKeyValues)
{
    CResourceName material("materials/sprites/redglow1.vmat");
    SetSpriteMaterial(LoadMaterialResource(g_pResourceSystem, material));
    CSprite::Spawn(pKeyValues);
    EntitySetMoveType(this, MOVETYPE_NONE, MOVECOLLIDE_DEFAULT);
    CollisionProp_DisableCollision(&m_Collision);
    SetEffects(m_fEffects | EF_NOSHADOW);
    CollisionProp_SetCollisionBounds(&m_Collision, vec3_origin, vec3_origin);
}
