// src: public Source SDK game/server/props.cpp CPhysicsProp::DrawDebugTextOverlays, GetMassEquivalent.
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_component.h"
#include "source2/server_env_explosion.h"
#include "source2/server_physics_object.h"
#include "source2/server_physics_impact_damage.h"

class CModel; // studio_hdr.h
int Model_FindMaterialGroup(const CModel* pModel, uint32_t nMaterialGroupHash); // src: server.dll:0xb9e9a0, -1 when there is none; guess: name
int32_t Server_AnimatingDrawDebugText(CBaseEntity* pSelf, uint64_t nDebugBits, uint32_t nFlags); // src: server.dll:0x6f76d0
extern int V_sprintf_safe(char (&pDest)[512], const char* pFormat, ...); // src: server.dll:0x3c6800

constexpr uint64_t OVERLAY_TEXT_BIT = 0x1;      // public Source SDK baseentity.h
constexpr uint32_t DEBUG_TEXT_PHYSICS = 0x800;  // src: guess - bit 11 of the second argument, as in server.dll:0x8c3d70
constexpr float POUNDS_PER_KG = 2.2f;           // public Source SDK vphysics_interface.h

// src: public Source SDK props.cpp; the table is server.dll:0x11758d0
struct massEquivalents_t {
    float flMaxMass;
    const char* pszName;
};
static massEquivalents_t s_MassEquivalents[] = {
    { 5e-6f, "snowflake" },         { 2.5e-3f, "ping-pong ball" }, { 5e-3f, "penny" },         { 0.05f, "golf ball" },
    { 0.17f, "billard ball" },      { 2.f, "bag of sugar" },       { 7.f, "male cat" },        { 10.f, "bowling ball" },
    { 30.f, "dog" },                { 60.f, "cheetah" },           { 90.f, "adult male human" }, { 250.f, "refrigerator" },
    { 600.f, "race horse" },        { 1000.f, "small car" },       { 1650.f, "medium car" },   { 2500.f, "large car" },
    { 6000.f, "t-rex" },            { 7200.f, "elephant" },        { 8e4f, "space shuttle" },  { 7e5f, "locomotive" },
    { 9.2e6f, "Eiffel tower" },     { 6e24f, "the Earth" },        { 7e24f, "really freaking heavy" },
};

constexpr unsigned int MASS_EQUIVALENT_COUNT = sizeof(s_MassEquivalents) / sizeof(s_MassEquivalents[0]);

static const char* GetMassEquivalent(float flMass) {
    for (int i = 0; i < MASS_EQUIVALENT_COUNT - 1; i++) {
        if (flMass < s_MassEquivalents[i].flMaxMass)
            return s_MassEquivalents[i].pszName;
    }
    return s_MassEquivalents[MASS_EQUIVALENT_COUNT - 1].pszName;
}

inline CSkeletonInstance* GetSkeleton(CGameSceneNode* pNode) { return static_cast<CSkeletonInstance*>(pNode->GetSkeletonForAnim()); }

inline const CModel* GetEntityModel(const CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = GetSkeleton(GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode);
    if (!pSkeleton)
        return nullptr;
    void* hModel = pSkeleton->m_modelState.m_hModel;
    return hModel ? *static_cast<const CModel**>(hModel) : nullptr;
}

inline uint32_t GetMaterialGroupHash(const CBaseEntity* pEntity) {
    if (CBodyComponentServer* pBodyComponent = GetBodyComponent(pEntity->m_pEntity)) {
        if (CSkeletonInstance* pSkeleton = GetSkeleton(pBodyComponent->m_pSceneNode))
            return pSkeleton->m_materialGroup;
    }
    return 0;
}

inline int GetSkin(const CBaseEntity* pEntity) {
    const CModel* pModel = GetEntityModel(pEntity);
    if (!pModel)
        return 0;
    int nSkin = Model_FindMaterialGroup(pModel, GetMaterialGroupHash(pEntity));
    return nSkin < 0 ? 0 : nSkin;
}

// server.dll:0x9289b0 (1749 B, 7 chunks)
int32_t CPhysicsProp::DrawDebugTextOverlays(uint64_t nDebugBits, uint32_t nFlags) {
    int32_t nTextOffset = Server_AnimatingDrawDebugText(this, nDebugBits, nFlags);

    if ((nDebugBits & OVERLAY_TEXT_BIT) && (nFlags & DEBUG_TEXT_PHYSICS)) {
        if (VPhysicsGetObject(this)) {
            char tempstr[512];
            V_sprintf_safe(tempstr, "Mass: %.2f kg / %.2f lb (%s)",
                           VPhysicsGetObject(this)->GetMass(),
                           VPhysicsGetObject(this)->GetMass() * POUNDS_PER_KG,
                           GetMassEquivalent(VPhysicsGetObject(this)->GetMass()));
            g_pEnvExplosionDebugOverlay->AddEntityText(this, nTextOffset, tempstr, 0, 255, 255, 255, 255);
            nTextOffset++;

            vphysics_objectstress_t stressOut;
            float flStress = CalculateObjectStress(VPhysicsGetObject(this), this, &stressOut);
            V_sprintf_safe(tempstr, "Stress: %.2f (%.2f / %.2f)", flStress, stressOut.exertedStress, stressOut.receivedStress);
            g_pEnvExplosionDebugOverlay->AddEntityText(this, nTextOffset, tempstr, 0, 255, 255, 255, 255);
            nTextOffset++;

            if (!VPhysicsGetObject(this)->IsMoveable()) {
                V_sprintf_safe(tempstr, "Motion Disabled");
                g_pEnvExplosionDebugOverlay->AddEntityText(this, nTextOffset, tempstr, 0, 255, 255, 255, 255);
                nTextOffset++;
            }

            if (m_iszBasePropData.m_pString != nullptr) {
                V_sprintf_safe(tempstr, "Base PropData: %s", m_iszBasePropData.m_pString);
                g_pEnvExplosionDebugOverlay->AddEntityText(this, nTextOffset, tempstr, 0, 255, 255, 255, 255);
                nTextOffset++;
            }

            if (m_bHasBreakPiecesOrCommands) {
                V_sprintf_safe(tempstr, "(Has breakpieces or commands)");
                g_pEnvExplosionDebugOverlay->AddEntityText(this, nTextOffset, tempstr, 0, 255, 255, 255, 255);
                nTextOffset++;
            }

            V_sprintf_safe(tempstr, "Skin: %d", GetSkin(this));
            g_pEnvExplosionDebugOverlay->AddEntityText(this, nTextOffset, tempstr, 0, 255, 255, 255, 255);
            nTextOffset++;

            CSkeletonInstance* pSkeleton = GetSkeleton(m_CBodyComponent->m_pSceneNode);
            uint8_t nMotionType = static_cast<uint8_t>(pSkeleton->m_modelState.m_nIdealMotionType);
            const char* pszMotion;
            if (nMotionType == 1) {
                pszMotion = m_bAwake ? "Dynamic - Awake" : "Dynamic - Asleep";
            } else if (nMotionType == 3) {
                pszMotion = "Kinematic";
            } else {
                pszMotion = "Fixed";
            }

            bool bNavIgnored = (CurTime() <= m_flNavIgnoreUntilTime);
            V_sprintf_safe(tempstr, "Health: %d, collision group: %d, motion: %s %s",
                           m_iHealth,
                           !GetCollisionProp() ? 4 : GetCollisionProp()->m_CollisionGroup,
                           pszMotion,
                           bNavIgnored ? "(NAV IGNORED)" : "");
            g_pEnvExplosionDebugOverlay->AddEntityText(this, nTextOffset, tempstr, 0, 255, 255, 255, 255);
            nTextOffset++;
        }
    }

    return nTextOffset;
}
