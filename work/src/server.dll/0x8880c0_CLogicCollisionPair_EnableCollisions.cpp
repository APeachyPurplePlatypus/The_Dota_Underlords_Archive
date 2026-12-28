// src: RTTI (.?AVCLogicCollisionPair@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CLogicCollisionPair sizeof 0x458, 4 fields, base CLogicalEntity 0x440);
//      public Source SDK game/server/physconstraint.cpp CLogicCollisionPair::EnableCollisions & FindEntity;
//      str ("PhysEnableEntityCollisions" @ server.dll:0x8cdd6b, "PhysDisableEntityCollisions" @ server.dll:0x8cdbcb);
//      calls CGameEntitySystem::FindEntityProcedural (slot 12), FindPhysicsObjectByName (server.dll:0x8b1820),
//            PhysEnableEntityCollisions (server.dll:0x8cdc60), PhysDisableEntityCollisions (server.dll:0x8cdac0).
// Reconstructed Source 2 server CLogicCollisionPair::EnableCollisions (server.dll:0x8880c0, 436 B).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entity_handle_lookup.h"
#include "source2/server_phys_world.h"
#include "source2/server_world.h"

extern CWorld* g_pWorldEntity; // src: server.dll:0x12b3bc8
void PhysEnableEntityCollisions(CBaseEntity* pEntity0, CBaseEntity* pEntity1);  // src: server.dll:0x8cdc60
void PhysDisableEntityCollisions(CBaseEntity* pEntity0, CBaseEntity* pEntity1); // src: server.dll:0x8cdac0

// ---- CLogicCollisionPair (schema server.dll.json: sizeof 0x458, 4 fields, base CLogicalEntity 0x440) ----
class CLogicCollisionPair : public CLogicalEntity {
public:
    void EnableCollisions(bool bEnable, CBaseEntity* pActivator, CBaseEntity* pCaller); // server.dll:0x8880c0 (436 B)
    CBaseEntity* FindEntity(CUtlSymbolLarge iszName, CBaseEntity* pActivator, CBaseEntity* pCaller);

    CUtlSymbolLarge m_nameAttach1; // +0x440
    CUtlSymbolLarge m_nameAttach2; // +0x448
    bool m_disabled;               // +0x450
    bool m_succeeded;              // +0x451
};
static_assert(offsetof(CLogicCollisionPair, m_nameAttach1) == 0x440, "CLogicCollisionPair::m_nameAttach1");
static_assert(offsetof(CLogicCollisionPair, m_nameAttach2) == 0x448, "CLogicCollisionPair::m_nameAttach2");
static_assert(offsetof(CLogicCollisionPair, m_disabled) == 0x450, "CLogicCollisionPair::m_disabled");
static_assert(offsetof(CLogicCollisionPair, m_succeeded) == 0x451, "CLogicCollisionPair::m_succeeded");
static_assert(sizeof(CLogicCollisionPair) == 0x458, "CLogicCollisionPair size");

// src: public Source SDK game/server/physconstraint.cpp CLogicCollisionPair::FindEntity
inline CBaseEntity* CLogicCollisionPair::FindEntity(CUtlSymbolLarge iszName, CBaseEntity* pActivator, CBaseEntity* pCaller) {
    CBaseEntity* pEntity = nullptr;
    if (iszName.m_pString) {
        pEntity = static_cast<CBaseEntity*>(
            g_pGameEntitySystem->FindEntityProcedural(iszName.m_pString, this, pActivator, pCaller));
        if (!pEntity) {
            IPhysicsObjectBody* pPhys = FindPhysicsObjectByName(iszName.m_pString, this);
            if (pPhys) {
                CBaseHandle hEnt;
                hEnt.m_Index = pPhys->GetEntityHandle();
                pEntity = EntityInstanceFromHandle(g_pEntityList, hEnt);
            }
        }
    }
    if (!pEntity) {
        pEntity = g_pWorldEntity;
    }
    return pEntity;
}

// server.dll:0x8880c0 (436 B)
void CLogicCollisionPair::EnableCollisions(bool bEnable, CBaseEntity* pActivator, CBaseEntity* pCaller) {
    CBaseEntity* pEntity1 = FindEntity(m_nameAttach1, pActivator, pCaller);
    CBaseEntity* pEntity2 = FindEntity(m_nameAttach2, pActivator, pCaller);
    if (pEntity1 && pEntity2 && pEntity1 != pEntity2) {
        m_succeeded = true;
        m_disabled = !bEnable;
        if (bEnable) {
            PhysEnableEntityCollisions(pEntity1, pEntity2);
        } else {
            PhysDisableEntityCollisions(pEntity1, pEntity2);
        }
    } else {
        m_succeeded = false;
    }
}
