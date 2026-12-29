// src: RTTI .?AVCBasePlayer@@ vtable slot 15 (+0x78); public Source SDK game/server/player.cpp CBasePlayer::Restore;
//      str "No Landmark:%s\n", ""
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/server_entities.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/csave_crestore.h"
#include "source2/entity2saverestore.h"
#include "source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CPlayerLocalData, m_bDucked)

static inline const CViewVectors* GetViewVectors() {
    return g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors;
}

// server.dll:0x8ea5b0 (595 B, slot 15)
int CBasePlayer::Restore(IRestore& restore) {
    if (!CBaseCombatCharacter::Restore(restore))
        return 0;

    if (!restore.GetGameSaveRestoreInfo()->m_bUseLandmark) {
        Msg("No Landmark:%s\n", "");
        CBaseEntity* pSpawnSpot = EntSelectSpawnPoint();
        const Vector& vecSpawnOrigin = pSpawnSpot->m_pGameSceneNode->m_vecOrigin.m_vecValue;
        float x = vecSpawnOrigin.x;
        float y = vecSpawnOrigin.y;
        float z = vecSpawnOrigin.z + 1.0f;
        m_pGameSceneNode->SetLocalOrigin(Vector(x, y, z));
        m_pGameSceneNode->SetLocalAngles(pSpawnSpot->m_pGameSceneNode->m_angRotation);
    }

    {
        QAngle angles = m_pl.v_angle;
        angles.z = 0.0f;
        SetLocalAngles(angles);
        m_afPhysicsFlags &= ~0x10u; // ~PFLAG_VPHYSICS_MOTIONCONTROLLER
        m_pl.v_angle.x = angles.x;
        m_pl.v_angle.y = angles.y;
        m_pl.v_angle.z = 0.0f;
    }
    m_nSnapFixAngle = 1; // FIXANGLE_ABSOLUTE
    m_bloodColor = 0;    // BLOOD_COLOR_RED

    if (m_fFlags & 2u) { // FL_DUCKING
        FixupCrouch();
        CollisionProp_SetCollisionBounds(&m_Collision, GetViewVectors()->m_vDuckHullMin, GetViewVectors()->m_vDuckHullMax);
        SetNetworkVar<CPlayerLocalData_NetworkVar_m_bDucked>(m_Local.m_bDucked, true);
    } else {
        SetNetworkVar<CPlayerLocalData_NetworkVar_m_bDucked>(m_Local.m_bDucked, false);
        CollisionProp_SetCollisionBounds(&m_Collision, GetViewVectors()->m_vHullMin, GetViewVectors()->m_vHullMax);
    }

    return 1;
}
