// src: RTTI .?AVCDCGGameMovement@@ / .?AVCGameMovement@@; client.dll:0x85e0a0 (640 B, 3 chunks);
//      public Source SDK 2013 game/shared/gamemovement.cpp CGameMovement::SetGroundEntity.
//      Multi-unit LTCG with mathlib_vec_compare_precise.cpp (client.dll:0x090880 Vector::operator!=,
//      0x08f040 operator==) and non-/GL COFF client.dll/0x7c6220_C_BaseEntity_GetRenderBounds.cpp:
//      shipped client.dll calls 0x090880/0x08f040 from non-/GL static libs (panorama/tier1), disabling
//      volatile-register IPRA while keeping whole-program read-only mod-ref IPA across Vector::operator!=.
// Area: game | Canonical recipe: 14.29.30148 --profile valve /GL -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include "source2/client_gamemovement.h"
#include "source2/gameentitysystem.h"
#include "source2/client_move_helper.h"

extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040
extern void SetGroundEntity(C_BaseEntity* pEntity, C_BaseEntity* pGround); // src: client.dll:0x8733d0

static inline const Vector& GetAbsVelocity(C_BaseEntity* pEntity) {
    pEntity->CalcAbsoluteVelocity();
    return pEntity->m_vecAbsVelocity;
}

static inline int EntitySystemEntryIndex(const CBaseHandle& h) {
    if (!h.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

static inline CEntityIdentity* GetEntityIdentity(CBaseHandle hEnt) {
    if (hEnt.m_Index == 0xFFFFFFFFu || hEnt.m_Index == 0xFFFFFFFEu)
        return nullptr;
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = reinterpret_cast<const CConcreteEntityListView*>(&g_pGameEntitySystem->m_EntityList)->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity;
}

static inline C_BaseEntity* LookupGameEntity(CBaseHandle hEnt) {
    CEntityIdentity* pIdentity = GetEntityIdentity(hEnt);
    if (!pIdentity)
        return nullptr;
    return reinterpret_cast<C_BaseEntity*>(pIdentity->m_pInstance);
}

static inline C_BaseEntity* GetGroundEntityFromHandle(const CBaseHandle& h) {
    return LookupGameEntity(CBaseHandle(EntitySystemEntryIndex(h) | ((int)h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS)));
}

// client.dll:0x85e0a0 (640 B, 3 chunks: 0x85e0a0, 0x85e0ac, 0x85e29d)
void CGameMovement::SetGroundEntity(trace_t* pm) {
    C_BaseEntity* newGround = pm ? static_cast<C_BaseEntity*>(pm->m_pEnt) : NULL;
    C_BaseEntity* oldGround = GetGroundEntityFromHandle(player->m_hGroundEntity);
    Vector vecBaseVelocity = player->GetBaseVelocity();

    if (!oldGround && newGround) {
        vecBaseVelocity -= GetAbsVelocity(newGround);
        vecBaseVelocity.z = GetAbsVelocity(newGround).z;
    } else if (oldGround && !newGround) {
        vecBaseVelocity += GetAbsVelocity(oldGround);
        vecBaseVelocity.z = GetAbsVelocity(oldGround).z;
    }

    player->SetBaseVelocity(vecBaseVelocity);
    ::SetGroundEntity(player, newGround);

    if (newGround) {
        CategorizeGroundSurface(*pm);
        player->m_flWaterJumpTime = 0;
        if (!pm->DidHitWorld()) {
            MoveHelper()->AddToTouched(pm, &mv->m_vecVelocity);
        }
        MoveHelper()->SetGroundNormal(pm->m_vHitNormal);
    } else {
        m_vecGroundNormal.Init(0.0f, 0.0f, 1.0f);
    }
}
