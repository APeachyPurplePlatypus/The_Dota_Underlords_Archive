// src: RTTI (.?AVCPropVRTrackedObject@@ in server.dll, vtable 0xf6d468 slot 7);
//      str "Invisible physics body for: %s" @ 0xf66260;
//      disasm server.dll:0x9200f0..0x920396 (678 B).
#define GAME_DLL
#include "source2/server_prop_vr_tracked_object.h"
#include "source2/server_entity_key_values.h"
#include "source2/server_phys_world.h"
#include "source2/game_physics_query.h"
#include "source2/fieldtype.h"
#include "source2/tier1/fmtstr.h"

static inline const char* GetEntityKeyValueString(CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) {
    const CEntityKeyValues::KeyValueInfo_t& kv = GetEntityKeyValue(pKV, nKeyHash);
    if (kv.m_nType == FIELD_CSTRING) {
        const char* pszVal = static_cast<const char*>(kv.m_pValue);
        if (pszVal && pszVal[0] != '\0') {
            return pszVal;
        }
    }
    return pszDefault;
}

// server.dll:0x9200f0 (678 B)
void CPropVRTrackedObject::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseAnimating::Spawn(pKeyValues);

    const char* pszDefaultModel = GetDefaultModelName();
    CEntityKeyValues* pKV = const_cast<CEntityKeyValues*>(pKeyValues);
    const char* pszModelName = GetEntityKeyValueString(pKV, 0xc8bfbc06u, pszDefaultModel);

    IVPhysics2World* pWorld = GetPhysicsWorld(this);
    m_pWeldBody = pWorld->CreateBody();
    m_pWeldBody->SetMotionType(1);
    m_pWeldBody->SetPosition(m_pGameSceneNode->GetAbsOrigin());
    {
        const QAngle& ang = m_pGameSceneNode->GetAbsAngles();
        const float flRadiansPerDegree = 3.14159265358979323846f / 180.0f;
        m_pWeldBody->SetOrientation(Quaternion(RadianEuler(
            ang.z * flRadiansPerDegree, ang.x * flRadiansPerDegree, ang.y * flRadiansPerDegree)));
    }
    m_pWeldBody->DisableCollisions();
    m_pWeldBody->SetDebugName(CFmtStr("Invisible physics body for: %s", pszModelName));
    m_pWeldBody->PbSlot202();

    m_bShouldBePhysicallyConstrained = GetEntityKeyValueBool(pKV, 0x19076fb3u, false);
    UpdatePhysicalConstraint();
    SetModel(pszModelName);
}
