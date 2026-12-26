// src: RTTI CPhysConstraint; server_entities.h (CBaseEntity::BaseSpawn 0x7d06f0, m_spawnflags +0x254);
//      public Source SDK game/server/physconstraint.cpp (SF_CONSTRAINT_NO_CONNECT_UNTIL_ACTIVATED, ActivateConstraint,
//      UTIL_Remove on failure); Server_RemoveEntity 0xb2b7e0 (work/src/server.dll/0x795f70_CProjectedDecal_StaticDecal.cpp)
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entities.h"

#define SF_CONSTRAINT_NO_CONNECT_UNTIL_ACTIVATED 0x0010

void Server_RemoveEntity(CGameEntitySystem* pEntitySystem, CBaseEntity* pEntity); // src: server.dll:0xb2b7e0

class CPhysConstraint : public CBaseEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;
    bool ActivateConstraint(); // src: server.dll:0x8a4b20
};

void CPhysConstraint::Spawn(const CEntityKeyValues* pKeyValues) {
    BaseSpawn();

    if (!static_cast<bool>((m_spawnflags >> 4) & 1u)) {
        if (!ActivateConstraint())
            Server_RemoveEntity(g_pGameEntitySystem, this);
    }
}
