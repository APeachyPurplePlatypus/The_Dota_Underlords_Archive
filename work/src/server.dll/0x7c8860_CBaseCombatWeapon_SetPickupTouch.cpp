// src: RTTI .?AVCBaseCombatWeapon@@ slot 271; public Source SDK basecombatweapon.cpp CBaseCombatWeapon::SetPickupTouch.
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"

enum { SF_NORESPAWN = 1 << 30 }; // public Source SDK baseentity.h

typedef void (CBaseEntity::*ENTITYFUNCPTR)(CBaseEntity* pOther); // public Source SDK baseentity.h

// src: public Source SDK baseentity.h SetTouch. server_entities.h declares m_pfnTouch as a plain function of (this, pOther).
static inline void SetTouch(CBaseEntity* pEntity, ENTITYFUNCPTR pfnTouch) {
    reinterpret_cast<ENTITYFUNCPTR&>(pEntity->m_pfnTouch) = pfnTouch;
}

// server.dll:0x7c8860 (190 B)
void CBaseCombatWeapon::SetPickupTouch() {
    CollisionProp_UpdateCollision(&m_Collision);
    SetTouch(this, static_cast<ENTITYFUNCPTR>(&CBaseCombatWeapon::DefaultTouch));

    if (gpGlobals->m_nMaxClients > 1) {
        if (m_spawnflags & SF_NORESPAWN) {
            Entity_SetThink(this, &CBaseEntity::SUB_Remove, 0.0f, ThinkContextToken(), nullptr);
            Entity_SetNextThink(this, CurTime() + 30.0f, ThinkContextToken());
        }
    }
}
