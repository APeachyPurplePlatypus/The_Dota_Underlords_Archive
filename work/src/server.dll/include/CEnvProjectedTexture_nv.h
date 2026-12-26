#pragma once
// src: RTTI CEnvProjectedTexture; schema CEnvProjectedTexture (server.dll.json: sizeof 0x7a0, base CModelPointEntity 0x638)
// Fields up to m_bAlwaysUpdate; m_bState and m_bAlwaysUpdate are networked variables (networkvar.h). The shared
// server_env_projected_texture.h declares them as plain bools (frozen), so this TU declares the class itself.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "../../../include/source2/server_model_point_entity.h"
#include "networkvar.h"

void FUN_007d06f0(CBaseEntity* pEnt, int nActivateType); // src: server.dll:0x7d06f0 (CBaseEntity vtable slot 9 body, called as the base Activate)
void FUN_00806810(CCollisionProperty* pCollision);       // src: server.dll:0x806810 (collision-property update; name unknown)
void FUN_008260f0();                                     // src: server.dll:0x8260f0 (CEnvProjectedTexture think function)

class CEnvProjectedTexture : public CModelPointEntity {
public:
    typedef CEnvProjectedTexture ThisClass;

    void Activate(int nActivateType); // vtable slot 9 (+0x48), same slot as 0x7d06f0

    CBaseHandle m_hTargetEntity;        // src: schema +0x638
    CNetworkVar(bool, m_bState);        // src: schema +0x63c
    CNetworkVar(bool, m_bAlwaysUpdate); // src: schema +0x63d
};
static_assert(offsetof(CEnvProjectedTexture, m_hTargetEntity) == 0x638, "m_hTargetEntity");
static_assert(offsetof(CEnvProjectedTexture, m_bState) == 0x63c, "m_bState");
static_assert(offsetof(CEnvProjectedTexture, m_bAlwaysUpdate) == 0x63d, "m_bAlwaysUpdate");
