// src: RTTI (`??_7CBasePlayer@@6B@`); schema (`work/schemas/server.dll.json`:
//      `CBaseEntity::m_pGameSceneNode` @ +0x1a0, `m_iHealth` @ +0x200, `m_takedamage` @ +0x209,
//      `m_iTeamNum` @ +0x23f, `m_bSessionPersister` @ +0x339,
//      `CBaseCombatCharacter::m_impactEnergyScale` @ +0x868,
//      `m_CurrentWeaponProficiency` @ +0x878, `CBasePlayer` 0x1510,
//      `m_pl` @ +0xce0, `m_nButtons` @ +0xd28, `m_afPhysicsFlags` @ +0xdb8,
//      `m_iObserverMode` @ +0xdfc, `m_iObserverLastMode` @ +0xe10,
//      `m_bForcedObserverMode` @ +0xe18, `m_vecSmoothedVelocity` @ +0xebc,
//      `m_iConnected` @ +0xf1c, `m_bIsLowViolence` @ +0xf20, `m_bSaveLoad` @ +0xf98).
// Area: game | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 CBasePlayer translation unit (player.cpp).

#include "../../include/source2/server_entities.h"
#include "../../include/source2/server_physics_object.h"

extern void* g_pPlayerVehicleToken;
extern CUtlVector<void*> g_Teams; // server.dll:0x12872a8

struct CPlayerHelpers {
    static bool NavArea_CheckTeam(void* pNavArea, uint8_t nTeam, int nFlags);               // server.dll:0xbba840
    static float VectorNormalize(Vector& vec);                                              // server.dll:0xb8f280
};

class IPlayerSessionManager {
public:
    virtual void SessSlot0(); virtual void SessSlot1(); virtual void SessSlot2(); virtual void SessSlot3();
    virtual void SessSlot4(); virtual void SessSlot5(); virtual void SessSlot6(); virtual void SessSlot7();
    virtual void SessSlot8(); virtual void SessSlot9(); virtual void SessSlot10(); virtual void SessSlot11();
    virtual void SessSlot12(); virtual void SessSlot13(); virtual void SessSlot14(); virtual void SessSlot15();
    virtual void SessSlot16(); virtual void SessSlot17(); virtual void SessSlot18(); virtual void SessSlot19();
    virtual void OnPlayerConnected(CBasePlayer* pPlayer); // slot 20 (+0xa0)
};
extern IPlayerSessionManager* g_pPlayerSessionMgr; // server.dll:0x11a4588

extern ConVar* g_pAutoaimMaxDistCvar; // server.dll:0x1289358

extern bool g_bHasInitialSpawnPoint; // server.dll:0x12b95f0
extern Vector g_vecInitialSpawnPos;  // server.dll:0x1289ef0
extern QAngle g_angInitialSpawnAng;  // server.dll:0x1289f00

struct CPlayerOriginNotifier {
    static void NotifyOriginChange(CBasePlayer* pPlayer, const Vector* pOrigin, const Vector* pRef, float flFrameTime);
    static void ResetSceneAngles(CGameSceneNode* pNode);                     // server.dll:0x759bd0
    static void SetSceneAngles(CGameSceneNode* pNode, const QAngle& angles); // server.dll:0x7598b0
};

int CBasePlayer::IsObserverMode() {
    return IsObserver() ? 1 : 0;
}

void CBasePlayer::UpdateOriginFrame() {
    CGameSceneNode* pNode = m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    CPlayerOriginNotifier::NotifyOriginChange(this, &pNode->m_vecAbsOrigin, &vec3_origin, gpGlobals->m_flFrameTime);
}

Vector CBasePlayer::GetEyeDirection2D() {
    return EyeDirection2D();
}

Vector CBasePlayer::GetHeadDirection3D() {
    return HeadDirection3D();
}

Vector CBasePlayer::GetEyeDirection3D() {
    return EyeDirection3D();
}

bool CBasePlayer::FInAimConeEntity(CBaseEntity* pEntity) {
    return FInAimConePoint(pEntity->BodyTarget(EyePosition(), true));
}

int CBaseCombatCharacter::OnTakeDamage_Dead(const CTakeDamageInfo& info) {
    if (m_takedamage != 1) {
        SetHealth(static_cast<int>(static_cast<float>(m_iHealth) - info.m_flDamage));
    }
    return 1;
}

int CBasePlayer::GetAmmoCountForItem(void* pItem) {
    if (pItem) {
        return FindAmmoSlot(pItem)->m_nCount;
    }
    return 0;
}

void CBaseCombatCharacter::VPhysicsCollision(int index, gamevcollisionevent_t* pEvent) {
    if (pEvent->pObjects[index]->GetMotionType() == 1) {
        VPhysicsShadowCollision(index, pEvent);
    }
}

Vector CBasePlayer::GetAttackSpread(CBaseCombatWeapon* pWeapon) {
    if (pWeapon) {
        return pWeapon->GetBulletSpread(m_CurrentWeaponProficiency);
    }
    Vector cone;
    cone.x = 0.13053f;
    cone.y = 0.13053f;
    cone.z = 0.13053f;
    return cone;
}

bool CBaseCombatCharacter::IsHiddenByFog(float range) {
    return GetFogObscuredRatio(range) >= 1.0f;
}

void CBaseCombatCharacter::ClearLastKnownArea() {
    IPlayerVehicle* pVeh = (m_pVehicleToken != g_pPlayerVehicleToken) ? nullptr : m_pVehicle;
    NotifyVehicleLeave(nullptr, pVeh);
    if (m_pVehicleToken == g_pPlayerVehicleToken && m_pVehicle) {
        m_pVehicle->SetupMove(this, nullptr);
    }
    ClearVehicleState();
}

bool CBasePlayer::FInViewConeEntity(CBaseEntity* pEntity) {
    return FInViewConePoint(pEntity->WorldSpaceCenter());
}

void CBasePlayer::FillPlayerTransmitInfo(CPlayerTransmitInfo* pInfo, void* pClientInfo) {
    bool bObserver = (m_afPhysicsFlags & 8u) != 0;
    pInfo->m_pClientInfo = pClientInfo;
    pInfo->m_pPlayer = this;
    pInfo->m_bIsHLTV = m_pl.hltv;
    int nTeam = m_iTeamNum;
    pInfo->m_pTeam = (nTeam < g_Teams.m_Size) ? g_Teams.m_Memory.Base()[nTeam] : nullptr;
    int nTeamCopy = m_iTeamNum;
    pInfo->m_iTeamNum = nTeamCopy;
    pInfo->m_iTeamNumCopy = nTeamCopy;
    pInfo->m_bFlag28 = false;
    pInfo->m_bIsLowViolence = m_bIsLowViolence;
    pInfo->m_bIsObserver = (m_afPhysicsFlags & 8u) != 0;
    if (bObserver) {
        pInfo->m_pObserverTarget = GetObserverTarget();
    } else {
        pInfo->m_pObserverTarget = nullptr;
    }
}

void CBasePlayer::ForceObserverMode(int nMode) {
    int nSavedLastMode = 6;
    if (m_iObserverMode == nMode) {
        return;
    }
    if (m_bForcedObserverMode) {
        nSavedLastMode = m_iObserverLastMode;
    }
    SetObserverMode(nMode);
    if (m_bForcedObserverMode) {
        m_iObserverLastMode = nSavedLastMode;
    }
    m_bForcedObserverMode = true;
}

void CBasePlayer::SnapEyeAngles(void* pUnused, const QAngle& viewAngles) {
    (void)pUnused;
    CPlayerOriginNotifier::ResetSceneAngles(m_pGameSceneNode);
    SetAbsVelocity(vec3_origin);
    CPlayerOriginNotifier::SetSceneAngles(m_pGameSceneNode, viewAngles);
    m_pl.v_angle.x = viewAngles.x;
    m_pl.v_angle.y = viewAngles.y;
    m_pl.v_angle.z = viewAngles.z;
    m_nSnapFixAngle = 1;
}

// server.dll:0x8e4fa0, slot 467. guess: name (asked by IsValidObserverTarget)
bool CBasePlayer::CanObserveTarget(CBaseEntity* pTarget) {
    if (!pTarget) {
        return false;
    }
    IsNetClient(); // open: the shipped code calls slot 106 on this and throws the result away (0x8e4fa0); the reason is not known
    return true;
}

Vector CBasePlayer::GetPlayerSmoothedVelocity() {
    if (IsInAVehicle()) {
        return static_cast<const CBasePlayer*>(this)->GetVehicle()->GetVehicleEnt()->GetSmoothedVelocity();
    }
    return m_vecSmoothedVelocity;
}

void CBasePlayer::OnPlayerConnected() {
    m_iConnected = 0;
    g_pPlayerSessionMgr->OnPlayerConnected(this);
    if (GetConnectionState() == 1) {
        m_bSessionPersister = true;
        if (g_bHasInitialSpawnPoint) {
            g_bHasInitialSpawnPoint = false;
            OnInitialSpawn(&g_vecInitialSpawnPos, &g_angInitialSpawnAng);
        }
    }
}

void CBasePlayer::Spawn(const CEntityKeyValues* pKeyValues) {
    CollisionProp_UpdateCollision(&m_Collision);
    CBaseCombatCharacter::Spawn(pKeyValues);
    OnPlayerStateReset(pKeyValues);
    m_bSaveLoad = false;
}

void CBasePlayer::ClearPlayerState() {
    RemoveAllItems(true);
    SetGroundEntity(nullptr);
    m_nButtons = 0;
    OnPlayerStateReset(nullptr);
}

Vector CBasePlayer::GetAutoaimVectorDefault(float flScale) {
    autoaim_params_t params;
    params.m_fScale = flScale;
    params.m_bStopShooting = false;
    params.m_fMaxDist = g_pAutoaimMaxDistCvar->m_fValue;
    params.m_fMaxDeflection = -1.0f;
    GetAutoaimVectorParams(params);
    return params.m_vecAutoAimDir;
}

Vector CBasePlayer::GetAutoaimVectorDist(float flScale, float flMaxDist) {
    autoaim_params_t params;
    params.m_fScale = flScale;
    params.m_fMaxDist = flMaxDist;
    params.m_fMaxDeflection = -1.0f;
    params.m_bStopShooting = false;
    GetAutoaimVectorParams(params);
    return params.m_vecAutoAimDir;
}

Vector CBasePlayer::GetAutoaimVectorFull(float flScale, float flMaxDist, float flMaxDeflect, int& nTargetState) {
    autoaim_params_t params;
    params.m_fScale = flScale;
    params.m_fMaxDist = flMaxDist;
    params.m_fMaxDeflection = flMaxDeflect;
    params.m_bStopShooting = false;
    GetAutoaimVectorParams(params);
    nTargetState = 0;
    if (params.m_bAutoAimTarget) {
        nTargetState = 1;
    } else if (params.m_bAutoAimAssisting) {
        nTargetState = 2;
    }
    return params.m_vecAutoAimDir;
}

void CBasePlayer::BecomeRagdollScaled(const CTakeDamageInfo& info) {
    float flOldScale = m_impactEnergyScale;
    m_impactEnergyScale = flOldScale * 0.125f;
    BaseCombatCharacterBecomeRagdoll(info, true);
    m_impactEnergyScale = flOldScale;
}

bool CBasePlayer::IsEnemyNavTeam(void* pNavArea) {
    return pNavArea ? !CPlayerHelpers::NavArea_CheckTeam(pNavArea, m_iTeamNum, 0) : false;
}

bool CBasePlayer::FInAimConeSpot(const Vector& vecSpot) {
    CGameSceneNode* pNode = m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    Vector vecLOS;
    vecLOS.x = vecSpot.x - pNode->m_vecAbsOrigin.x;
    vecLOS.y = vecSpot.y - pNode->m_vecAbsOrigin.y;
    vecLOS.z = 0.0f;
    CPlayerHelpers::VectorNormalize(vecLOS);
    Vector vecEyeDir = EyeDirection3D();
    float flDot = vecEyeDir.x * vecLOS.x;
    flDot += vecEyeDir.y * vecLOS.y;
    flDot += vecEyeDir.z * vecLOS.z;
    return flDot > 0.994;
}

void CBasePlayer::UpdatePlayerCollisionBounds() {
    if (m_fFlags & 2u) {
        const CViewVectors* pMaxVec = g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors;
        const CViewVectors* pMinVec = g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors;
        CollisionProp_SetCollisionBounds(&m_Collision, pMinVec->m_vDuckHullMin, pMaxVec->m_vDuckHullMax);
    } else {
        const CViewVectors* pMaxVec = g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors;
        const CViewVectors* pMinVec = g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors;
        CollisionProp_SetCollisionBounds(&m_Collision, pMinVec->m_vHullMin, pMaxVec->m_vHullMax);
    }
}

bool CBaseCombatCharacter::IsLookingTowards(const Vector& vecSpot, float flTol) {
    Vector vecEye = EyePosition();
    Vector vecLOS;
    vecLOS.x = vecSpot.x - vecEye.x;
    vecLOS.y = vecSpot.y - vecEye.y;
    vecLOS.z = vecSpot.z - vecEye.z;
    CPlayerHelpers::VectorNormalize(vecLOS);
    Vector vecFwd;
    AngleVectors(EyeAngles(), &vecFwd, nullptr, nullptr);
    float flDot = vecFwd.y * vecLOS.y + vecFwd.x * vecLOS.x + vecFwd.z * vecLOS.z;
    return flDot >= flTol;
}
