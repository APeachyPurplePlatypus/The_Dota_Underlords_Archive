// src: RTTI (.?AVCFuncRotating@@ in server.dll, slot 7 = Spawn, 0x7f7de0, 1574 B, 8 chained chunks);
//      public Source SDK game/server/bmodels.cpp CFuncRotating::Spawn;
//      str "DoorSound.Null"; callees CBaseEntity::Spawn (0x7d94a0), AllocPooledString (0xb1fe70),
//      CEntityKeyValues::HasKey (0xb38060), VariantToFloat (0x3c2130), CollisionProp_SetSolid (0x8056a0),
//      SetMoveType (0x7d8f10), SetModel (0x7043b0), BaseModelEntityApplySpawnKeyValues (0x704540).
#define GAME_DLL
#include <math.h>
#include <string.h>
#include "source2/server_func_rotating.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_key_values.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_motion.h"
#include "source2/fieldtype.h"

extern CEntitySystem* g_pEntitySystem; // src: server.dll:0x12538a0

enum {
    SF_BRUSH_ROTATE_START_ON     = 0x0001,
    SF_BRUSH_ROTATE_BACKWARDS    = 0x0002,
    SF_BRUSH_ROTATE_Z_AXIS       = 0x0004,
    SF_BRUSH_ROTATE_X_AXIS       = 0x0008,
    SF_BRUSH_ROTATE_HURT         = 0x0020,
    SF_BRUSH_ROTATE_NOT_SOLID    = 0x0040,
    SF_BRUSH_ROTATE_SMALLRADIUS  = 0x0080,
    SF_BRUSH_ROTATE_MEDIUMRADIUS = 0x0100,
    SF_BRUSH_ROTATE_CLIENTSIDE   = 0x0400,
};

static const float ATTN_NORM   = 0.8f;
static const float ATTN_IDLE   = 2.0f;
static const float ATTN_STATIC = 1.25f;

static inline bool HasSpawnFlags(uint32_t nSpawnFlags, uint32_t nFlag) {
    return (nSpawnFlags & nFlag) != 0;
}

static inline float GetEntityKeyValueFloat(const CEntityKeyValues* pKV, uint32_t nKeyHash, float flDefault) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(const_cast<CEntityKeyValues*>(pKV), nKeyHash);
    float flResult = flDefault;
    VariantToFloat(&value, &flResult);
    return flResult;
}

static inline const char* GetEntityKeyValueString(const CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(const_cast<CEntityKeyValues*>(pKV), nKeyHash);
    if (value.m_nType == FIELD_CSTRING) {
        const char* pszVal = static_cast<const char*>(value.m_pValue);
        if (pszVal && pszVal[0] != '\0') {
            return pszVal;
        }
    }
    return pszDefault;
}

typedef void (CBaseEntity::*TOUCHPTR)(CBaseEntity* pOther);

// server.dll:0x7f7de0 (1574 B, 8 chained chunks)
void CFuncRotating::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseEntity::Spawn(pKeyValues);

    const char* pszSound = m_NoiseRunning.m_pString;
    if (!pszSound || static_cast<int>(strlen(pszSound)) == 0) {
        CUtlSymbolLarge iszSound = g_pEntitySystem->AllocPooledString("DoorSound.Null");
        m_NoiseRunning = iszSound;
    }

    if (pKeyValues->HasKey(0xc05c2cd5u)) {
        m_flFanFriction = GetEntityKeyValueFloat(pKeyValues, 0xc05c2cd5u, 0.0f) * 0.01f;
    }

    if (pKeyValues->HasKey(0x5caf96bfu)) {
        float flVol = GetEntityKeyValueFloat(pKeyValues, 0x5caf96bfu, 0.0f) * 0.1f;
        m_flVolume = static_cast<float>((flVol > 1.0) ? 1.0 : ((flVol < 0.0) ? 0.0 : flVol));
    }
    if (m_flVolume == 0.0f) {
        m_flVolume = 1.0f;
    }

    if (HasSpawnFlags(m_spawnflags, SF_BRUSH_ROTATE_SMALLRADIUS)) {
        m_flAttenuation = ATTN_IDLE;
    } else if (HasSpawnFlags(m_spawnflags, SF_BRUSH_ROTATE_MEDIUMRADIUS)) {
        m_flAttenuation = ATTN_STATIC;
    } else {
        m_flAttenuation = ATTN_NORM;
    }

    if (m_flFanFriction == 0.0f) {
        m_flFanFriction = 1.0f;
    }

    if (HasSpawnFlags(m_spawnflags, SF_BRUSH_ROTATE_Z_AXIS)) {
        m_vecMoveAng = Vector(0.0f, 0.0f, 1.0f);
    } else if (HasSpawnFlags(m_spawnflags, SF_BRUSH_ROTATE_X_AXIS)) {
        m_vecMoveAng = Vector(1.0f, 0.0f, 0.0f);
    } else {
        m_vecMoveAng = Vector(0.0f, 1.0f, 0.0f);
    }

    if (HasSpawnFlags(m_spawnflags, SF_BRUSH_ROTATE_BACKWARDS)) {
        m_vecMoveAng = m_vecMoveAng * -1.0f;
    }

    CollisionProp_SetSolid(&m_Collision, 6); // SOLID_VPHYSICS
    if (HasSpawnFlags(m_spawnflags, SF_BRUSH_ROTATE_NOT_SOLID)) {
        CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    }

    EntitySetMoveType(this, 7, 0); // MOVETYPE_PUSH, MOVECOLLIDE_DEFAULT

    const char* pszSafePath = GetEntityKeyValueString(pKeyValues, 0xc8bfbc06u, "");
    const char* pszModel = pszSafePath;
    if (!pszSafePath) {
        pszSafePath = "";
    }
    SetModel(*pszSafePath ? pszModel : "");
    BaseModelEntityApplySpawnKeyValues(this, pKeyValues);

    m_pfnUse = static_cast<USEPTR>(&CFuncRotating::RotatingUse);

    m_flMaxSpeed = fabsf(m_flMaxSpeed);
    if (m_flMaxSpeed == 0.0f) {
        m_flMaxSpeed = 100.0f;
    }

    if (HasSpawnFlags(m_spawnflags, SF_BRUSH_ROTATE_START_ON)) {
        SetThink(&CBaseEntity::SUB_CallUseToggle, 0.0f, CUtlStringToken(), nullptr);
        SetNextThink(static_cast<float>(CurTime() + 0.2), CUtlStringToken());
    }

    if (HasSpawnFlags(m_spawnflags, SF_BRUSH_ROTATE_HURT)) {
        reinterpret_cast<TOUCHPTR&>(m_pfnTouch) = static_cast<TOUCHPTR>(&CFuncRotating::HurtTouch);
    }

    m_flSpeed = 0.0f;
    CreateVPhysics();

    m_angStart = GetLocalAngles();
    if (HasSpawnFlags(m_spawnflags, SF_BRUSH_ROTATE_CLIENTSIDE)) {
        m_vecClientOrigin = m_pGameSceneNode->m_vecOrigin.m_vecValue;
        m_vecClientAngles = GetLocalAngles();
    }
}
