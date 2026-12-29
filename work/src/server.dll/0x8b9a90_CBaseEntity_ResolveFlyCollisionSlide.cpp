// src: public Source SDK game/server/physics.cpp CBaseEntity::ResolveFlyCollisionSlide;
//      CBaseEntity vtable slot 132 (+0x420) in server.dll:0xefe470 (server.dll:0x8b9a90, 400 B).
//      Calls CBaseEntity::CalcAbsoluteVelocity (0x7dcf30), CBaseEntity::SetAbsVelocity (0x3acbb0),
//      CBaseEntity::GetCollisionProp (vtable +0xd8), CBaseEntity::SetGroundEntity (0x8bb600).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/server_entities.h"
#include "source2/gamemovement.h"

extern ConVar sv_gravity;           // src: server.dll:0x1285e90 (m_pParent @ 0x1285ec8)
extern CGlobalVarsBase* gpGlobals;  // src: server.dll:0x125e630

enum {
    FLY_EFL_DIRTY_ABSVELOCITY = 1 << 12,
    FLY_FSOLID_NOT_SOLID = 0x0001,
    FLY_SOLID_BSP = 1,
    FLY_SOLID_BBOX = 2,
    FLY_SOLID_VPHYSICS = 6,
};

static inline const Vector& GetEntityAbsVelocity(CBaseEntity* pEntity) {
    if (pEntity->IsEFlagSet(FLY_EFL_DIRTY_ABSVELOCITY)) {
        pEntity->CalcAbsoluteVelocity();
    }
    return pEntity->m_vecAbsVelocity;
}

static inline uint8_t GetEntitySolidFlags(CBaseEntity* pEntity) {
    return pEntity->GetCollisionProp() ? pEntity->GetCollisionProp()->m_usSolidFlags : 0;
}

static inline int8_t GetEntitySolid(CBaseEntity* pEntity) {
    return pEntity->GetCollisionProp() ? pEntity->GetCollisionProp()->m_nSolidType : 0;
}

static inline bool IsEntityStandable(CBaseEntity* pEntity) {
    if (GetEntitySolidFlags(pEntity) & FLY_FSOLID_NOT_SOLID) {
        return false;
    }
    if (GetEntitySolid(pEntity) == FLY_SOLID_BSP || GetEntitySolid(pEntity) == FLY_SOLID_VPHYSICS ||
        GetEntitySolid(pEntity) == FLY_SOLID_BBOX) {
        return true;
    }
    return true;
}

// src: public Source SDK CBaseEntity::ResolveFlyCollisionSlide (CBaseEntity slot 132, server.dll:0x8b9a90, 400 B)
void Server_ResolveFlyCollisionSlide(CBaseEntity* pEntity, CGameTrace& trace, Vector& vecVelocity) {
    if (trace.m_vHitNormal.z > 0.7) {
        const Vector& vecAbsVel = GetEntityAbsVelocity(pEntity);
        vecVelocity.x = pEntity->m_vecBaseVelocity.x + vecAbsVel.x;
        vecVelocity.y = pEntity->m_vecBaseVelocity.y + vecAbsVel.y;
        vecVelocity.z = pEntity->m_vecBaseVelocity.z + vecAbsVel.z;

        CBaseEntity* pHitEntity = static_cast<CBaseEntity*>(trace.m_pEnt);
        float flGravity = pEntity->m_flGravity;
        if (flGravity == 0.0f) {
            flGravity = 1.0f;
        }
        flGravity = flGravity * sv_gravity.GetFloat() * gpGlobals->m_flFrameTime;

        if (vecVelocity.z < flGravity) {
            Vector vecCurVel = GetEntityAbsVelocity(pEntity);
            vecCurVel.z = 0.0f;
            pEntity->SetAbsVelocity(vecCurVel);
        }

        if (IsEntityStandable(pHitEntity)) {
            pEntity->SetGroundEntity(pHitEntity);
        }
    }
}
