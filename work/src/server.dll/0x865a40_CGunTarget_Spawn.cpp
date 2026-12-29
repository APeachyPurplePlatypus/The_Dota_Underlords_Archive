// src: RTTI (.?AVCGunTarget@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_gun_target.h);
//      public Source SDK 2013 game/server/guntarget.cpp CGunTarget::Spawn;
//      vtable slot 7 (Spawn), calls CreateVPhysics (slot 53, +0x1a8).
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_gun_target.h"
#include "source2/networkvar_plain_member.h"
#include "source2/fieldtype.h"
#include "source2/server_entity_attributes.h"
#include "source2/server_entity_key_values.h"
#include "source2/server_entity_motion.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_takedamage)
NETWORK_VAR_CHANGER(CBaseEntity, m_fFlags)

// src: public Source SDK const.h & guntarget.cpp
enum { SOLID_BSP = 1 };
enum { MOVETYPE_PUSH = 7, MOVECOLLIDE_DEFAULT = 0 };
enum { DAMAGE_NO = 0 };
enum { FL_NPC = 1 << 13 };
enum { SF_GUNTARGET_START_ON = 1 };

static inline void GunTarget_AddFlag(CBaseEntity* pEntity, uint32_t nFlags) {
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags | nFlags);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}

// src: guess - accepts nonempty C strings from the spawn keys (twin of client_info_visibility_box.h).
static inline const char* GunTarget_GetNonemptyEntityKeyValueString(const CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) {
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

// server.dll:0x865a40 (631 B)
void CGunTarget::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseEntity::Spawn(pKeyValues);
    CollisionProp_SetSolid(&m_Collision, SOLID_BSP);
    EntitySetMoveType(this, MOVETYPE_PUSH, MOVECOLLIDE_DEFAULT);

    constexpr uint32_t kModelKey = 0xc8bfbc06u;
    const char* pszSafePath = GunTarget_GetNonemptyEntityKeyValueString(pKeyValues, kModelKey, "");
    const char* pszModel = pszSafePath;
    if (!pszSafePath) {
        pszSafePath = "";
    }
    const char* pszPath = *pszSafePath ? pszModel : "";
    SetModel(pszPath);
    ApplyModelSecondaryKeyValues(this, pKeyValues);

    if (m_flSpeed == 0.0f) {
        m_flSpeed = 100.0f;
    }

    SetNetworkVar<CBaseEntity_NetworkVar_m_takedamage>(m_takedamage, static_cast<uint8_t>(DAMAGE_NO));
    SetEntityAttribute(m_pEntity, g_takeDamageAttribute, DAMAGE_NO);
    GunTarget_AddFlag(this, FL_NPC);

    int32_t nHealth = m_iHealth;
    m_on = false;
    m_iMaxHealth = nHealth;

    if (m_spawnflags & SF_GUNTARGET_START_ON) {
        m_pfnMoveDone = static_cast<BASEPTR>(&CGunTarget::Start);
        SetMoveDoneTime(0.3f);
    }

    CreateVPhysics();
}
