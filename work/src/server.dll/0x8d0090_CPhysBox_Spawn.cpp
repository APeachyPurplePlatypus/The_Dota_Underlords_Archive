// src: RTTI (.?AVCPhysBox@@ in server.dll, vtable slot 7);
//      schema (work/schemas/server.dll.json via server_phys_box.h & server_breakable.h);
//      str ("func_physbox '%s' at (%.2f, %.2f, %.2f) with model '%s' has no physics!\n", "None");
//      public Source SDK 2013 game/server/physobj.cpp (CPhysBox::Spawn).
#define GAME_DLL
#include <float.h>
#include <stdint.h>

#include "source2/fieldtype.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_component.h"
#include "source2/server_entity_key_values.h"
#include "source2/server_entity_motion.h"
#include "source2/server_phys_box.h"
#include "source2/studio_hdr.h"
#include "include/server_take_damage_mode.h"

extern "C" {
__declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int count);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

NETWORK_VAR_CHANGER(CBaseEntity, m_spawnflags)
NETWORK_VAR_CHANGER(CBaseEntity, m_flNavIgnoreUntilTime)

static constexpr uint32_t KEY_HASH_MODEL = 0xc8bfbc06u;

static inline const char* GetEntityKeyValueString(const CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) {
    const CEntityKeyValues::KeyValueInfo_t& kv = GetEntityKeyValue(const_cast<CEntityKeyValues*>(pKV), nKeyHash);
    if (kv.m_nType == FIELD_CSTRING) {
        const char* pszVal = static_cast<const char*>(kv.m_pValue);
        if (pszVal && pszVal[0] != '\0') {
            return pszVal;
        }
    }
    return pszDefault;
}

static inline const CStudioHdr* GetEntityModelHdr(const CEntityIdentity* pIdentity) {
    CBodyComponentServer* pBody = GetBodyComponent(pIdentity);
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim());
    if (pSkeleton && pSkeleton->m_modelState.m_hModel) {
        return *reinterpret_cast<const CStudioHdr* const*>(pSkeleton->m_modelState.m_hModel);
    }
    return nullptr;
}

// server.dll:0x8d0090 (1663 B)
void CPhysBox::Spawn(const CEntityKeyValues* pKeyValues) {
    BaseClass::Spawn(pKeyValues);

    m_flDmgModBullet = func_breakdmg_bullet.GetFloat();
    m_flDmgModClub = func_breakdmg_club.GetFloat();
    m_flDmgModExplosive = func_breakdmg_explosive.GetFloat();
    m_flDmgModFire = 1.0f;

    if (m_iszPropData.m_pString && _V_strncmp(m_iszPropData.m_pString, "None", 4) != 0) {
        Server_PropDataParseFromBase(g_pPropDataSystem, this, static_cast<IBreakableWithPropData*>(this), m_iszPropData.String(), false);
    }

    int nMaxHealth = (m_iHealth > 0) ? m_iHealth : 1;
    m_iMaxHealth = nMaxHealth;

    if (HasSpawnFlags(SF_PHYSBOX_NODAMAGE)) {
        SetTakeDamage(this, DAMAGE_EVENTS_ONLY);
        SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(m_spawnflags, m_spawnflags | SF_BREAK_DONT_TAKE_PHYSICS_DAMAGE);
    } else if (m_iHealth == 0) {
        SetTakeDamage(this, DAMAGE_EVENTS_ONLY);
        SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(m_spawnflags, m_spawnflags | SF_BREAK_DONT_TAKE_PHYSICS_DAMAGE);
    } else {
        SetTakeDamage(this, DAMAGE_YES);
    }

    EntitySetMoveType(this, 0, 0);
    SetAbsVelocity(vec3_origin);

    const char* pszSafePath = GetEntityKeyValueString(pKeyValues, KEY_HASH_MODEL, "");
    const char* pszModel = pszSafePath;
    if (!pszSafePath) {
        pszSafePath = "";
    }
    SetModel(*pszSafePath ? pszModel : "");
    Server_PhysBoxApplySpawnKeyValues(this, pKeyValues);

    CollisionProp_SetSolid(&m_Collision, 6);

    if (HasSpawnFlags(SF_PHYSBOX_DEBRIS)) {
        CollisionProp_SetCollisionGroup(&m_Collision, 5);
    }

    if (m_bNotSolidToWorld) {
        CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    }

    if (!CreateVPhysics()) {
        const CStudioHdr* pModel = GetEntityModelHdr(m_pEntity);
        const Vector& vecOriginZ = m_pGameSceneNode->GetAbsOrigin();
        const Vector& vecOriginY = m_pGameSceneNode->GetAbsOrigin();
        const Vector& vecOriginX = m_pGameSceneNode->GetAbsOrigin();
        const char* pszDebugName = Server_PhysBoxIdentityDebugName(m_pEntity);
        const char* pszModelName = pModel->pszName();
        Warning("func_physbox '%s' at (%.2f, %.2f, %.2f) with model '%s' has no physics!\n",
                pszDebugName, vecOriginX.x, vecOriginY.y, vecOriginZ.z, pszModelName);
        Server_RemoveEntity(g_pGameEntitySystem, this);
        return;
    }

    m_hCarryingPlayer = CHandle<CBasePlayer>();
    if (m_impactEnergyScale == 0.0f) {
        m_impactEnergyScale = 1.0f;
    }

    if (HasSpawnFlags(SF_PHYSBOX_NAV_IGNORE)) {
        if (FLT_MAX > m_flNavIgnoreUntilTime) {
            SetNetworkVar<CBaseEntity_NetworkVar_m_flNavIgnoreUntilTime>(m_flNavIgnoreUntilTime, FLT_MAX);
        }
    }
}
