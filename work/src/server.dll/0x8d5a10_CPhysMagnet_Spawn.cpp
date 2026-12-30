// src: RTTI (.?AVCPhysMagnet@@ in server.dll, primary vtable slot 7 -> 0x8d5a10);
//      schema (work/schemas/server.dll.json: CPhysMagnet 0x830, base CBaseAnimating 0x7a0);
//      public Source SDK 2013 game/server/phys_magnet.cpp CPhysMagnet::Spawn;
//      callees server.dll:0x6f2410 (CBaseAnimating::Spawn), 0x804db0 (CollisionProp_UpdateCollision),
//              0x7043b0 (CBaseModelEntity::SetModel), 0x704540 (ApplyModelSecondaryKeyValues),
//              0x3c6b40 (CAttributeList::SetAttribute), 0x8044c0 (CollisionProp_SetSolidParams),
//              0x787a10 (CModelStateMotion::OnIdealMotionTypeChanged), 0xb155b0 (GetEntityDataObject),
//              0x8b7420 (NotifyMotionEnabled).
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_disable_motion.h"
#include "source2/server_phys_magnet.h"
#include "source2/server_physics_object.h"
#include "source2/networkvar_plain_member.h"
#include "source2/fieldtype.h"
#include "source2/server_entity_attributes.h"
#include "source2/server_entity_key_values.h"
#include "source2/server_gun_target.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_takedamage)

enum {
    DAMAGE_EVENTS_ONLY = 1,       // public Source SDK const.h
    COLLISION_GROUP_DEFAULT = 4,  // server_phys_box.h / 0x8d0710
    SF_MAGNET_ASLEEP = 1 << 0,    // public Source SDK phys_magnet.cpp
    SF_MAGNET_MOTIONDISABLED = 1 << 1, // public Source SDK phys_magnet.cpp
};

static inline const char* PhysMagnet_GetNonemptyEntityKeyValueString(const CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) {
    int nIndex = -1;
    for (int i = 0; i < pKV->m_Keys.Count(); ++i) {
        const uint32_t* pKeys = pKV->m_Keys.Base();
        if (pKeys[i] == nKeyHash) {
            nIndex = i;
            break;
        }
    }
    const CEntityKeyValues::KeyValueInfo_t& value = (nIndex >= 0) ? pKV->m_Values[nIndex] : g_NullEntityKeyValue;
    if (value.m_nType == FIELD_CSTRING) {
        const char* pszValue = static_cast<const char*>(value.m_pValue);
        if (pszValue && *pszValue) {
            return pszValue;
        }
    }
    return pszDefault;
}

// server.dll:0x8d5a10 (747 B)
void CPhysMagnet::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseAnimating::Spawn(pKeyValues);

    CollisionProp_UpdateCollision(&m_Collision);

    constexpr uint32_t kModelKey = 0xc8bfbc06u;
    const char* pszSafePath = PhysMagnet_GetNonemptyEntityKeyValueString(pKeyValues, kModelKey, "");
    const char* pszModel = pszSafePath;
    if (!pszSafePath) {
        pszSafePath = "";
    }
    SetModel(*pszSafePath ? pszModel : "");
    ApplyModelSecondaryKeyValues(this, pKeyValues);

    SetNetworkVar<CBaseEntity_NetworkVar_m_takedamage>(m_takedamage, static_cast<uint8_t>(DAMAGE_EVENTS_ONLY));
    SetEntityAttribute(m_pEntity, g_takeDamageAttribute, DAMAGE_EVENTS_ONLY);

    IPhysicsObjectAggregate* pAggregate = static_cast<IPhysicsObjectAggregate*>(
        CollisionProp_SetSolidParams(&m_Collision, 1, COLLISION_GROUP_DEFAULT, true));
    if (pAggregate) {
        if (m_massScale > 0.0f && m_massScale != 1.0f) {
            pAggregate->SetMass(pAggregate->GetMass() * m_massScale);
        }
        if (!static_cast<bool>(m_spawnflags & SF_MAGNET_ASLEEP)) {
            pAggregate->Wake();
        }
        if (static_cast<bool>((m_spawnflags >> 1) & 1u)) {
            EntityDisableMotion(this);
        }
    }

    m_bActive = true;
    m_flTotalMass = 0.0f;
    m_flNextSuckTime = 0.0f;
}
