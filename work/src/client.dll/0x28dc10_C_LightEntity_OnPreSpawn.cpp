// src: RTTI .?AVC_LightEntity@@, .?AVC_LightEnvironmentEntity@@ (vtable client.dll:0xd67b08 slot 7)
#include "source2/client_entity_model.h"
#include "source2/client_light_entity.h"

void CollisionProp_SetSurroundingBoundsType(CCollisionProperty* pProp, uint8_t nType); // src: client.dll:0x8345a0; the shipped function has lost two unused arguments at link time
void EntityInstance_PreSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV); // src: client.dll:0xa69540; guess: name

static const uint8_t USE_GAME_CODE = 4; // public SDK SurroundingBoundsType_t

// client.dll:0x28dc10 (187 B)
void C_LightEntity::OnPreSpawn(CEntityKeyValues* pKV) {
    SetEntityModel(this, nullptr); // a light has no model
    CollisionProp_SetSurroundingBoundsType(&m_Collision, USE_GAME_CODE);
    EntityInstance_PreSpawn(this, pKV);
    Spawn(pKV);
}
