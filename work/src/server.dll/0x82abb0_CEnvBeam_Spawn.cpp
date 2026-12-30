// src: RTTI .?AVCEnvBeam@@ vtable slot 7 (server.dll:0x82abb0, 1418 B, 9 chained chunks);
//      public Source SDK game/server/EnvBeam.cpp CEnvBeam::Spawn;
//      str ".vmat"; imp tier0.dll!_V_strncpy, V_stristr_fast, _V_SetExtension, CBufferString::Purge.
#include "source2/server_env_beam.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_effects.h"
#include "source2/mathlib/vector_compare.h"
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#endif
#include "source2/interfaces/iresourcesystem.h"
#include "source2/tier1/resourcename.h"

void VectorITransform(const Vector& in1, const matrix3x4_t& in2, Vector& out); // src: server.dll:0xb8f1e0

static inline void WorldToEntitySpace(const CBaseEntity* pEntity, const Vector& in, Vector* pOut) {
    if (pEntity->m_pGameSceneNode->GetAbsAngles() == vec3_angle) {
        const Vector& vOrigin = pEntity->m_pGameSceneNode->GetAbsOrigin();
        pOut->x = in.x - vOrigin.x;
        pOut->y = in.y - vOrigin.y;
        pOut->z = in.z - vOrigin.z;
    } else {
        CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
        pNode->UpdateWorldSpace();
        VectorITransform(in, *reinterpret_cast<const matrix3x4_t*>(pNode->m_mNodeToWorld), *pOut);
    }
}

enum {
    SF_BEAM_STARTON = 0x0001,
    SF_BEAM_TEMPORARY = 0x0008,
    SF_BEAM_TAPERED = 0x0200,
};

static const float MAX_BEAM_NOISEAMPLITUDE = 64.0f; // src: server.dll .rdata 0xfb6400
static const float TICK_NEVER_THINK = -1.0f;        // src: server.dll .rdata 0xfb65f4

inline bool HasSpawnFlag(uint32_t nSpawnFlags, uint32_t nFlag) {
    return (nSpawnFlags & nFlag) != 0;
}

static inline CWeakHandle<InfoForResourceTypeIMaterial2> LoadMaterialResource(IResourceSystem* pResourceSystem, const CResourceName& name) {
    if (!name.IsEmpty() && name.IsType(RESOURCE_TYPE_MATERIAL))
        return pResourceSystem->FindOrRegisterResourceByName(name, true);
    return nullptr;
}

static inline bool VectorIsZero(const Vector& v, float tolerance = 0.01f) {
    return (v.x > -tolerance && v.x < tolerance &&
            v.y > -tolerance && v.y < tolerance &&
            v.z > -tolerance && v.z < tolerance);
}

// server.dll:0x82abb0 (1418 B, chained)
void CEnvBeam::Spawn(const CEntityKeyValues* pKeyValues) {
    if (!m_iszSpriteName) {
        SetThink(&CBaseEntity::SUB_Remove, 0.0f, CUtlStringToken(), nullptr);
        return;
    }

    CBaseEntity::Spawn(pKeyValues);
    BeamInitBounds();

    char szMaterial[512];
    const char* pszName = m_iszSpriteName ? m_iszSpriteName : "";
    _V_strncpy(szMaterial, pszName, sizeof(szMaterial));
    if (!V_stristr_fast(szMaterial, ".vmat")) {
        _V_SetExtension(szMaterial, ".vmat", sizeof(szMaterial));
    }
    CWeakHandle<InfoForResourceTypeIMaterial2> hMat = LoadMaterialResource(g_pResourceSystem, CResourceName(szMaterial));
    m_spriteTexture = hMat;

    m_noiseAmplitude = (m_noiseAmplitude < MAX_BEAM_NOISEAMPLITUDE) ? m_noiseAmplitude : MAX_BEAM_NOISEAMPLITUDE;

    if (HasSpawnFlag(m_spawnflags, SF_BEAM_TAPERED)) {
        SetWidth(m_boltWidth);
        SetEndWidth(0.0f);
    } else {
        SetWidth(m_boltWidth);
        SetEndWidth(GetWidth());
    }

    if (VectorIsZero(m_vEndPointWorld)) {
        m_vEndPointRelative.x = m_vEndPointRelative.y = m_vEndPointRelative.z = 0.0f;
    } else {
        WorldToEntitySpace(this, m_vEndPointWorld, &m_vEndPointRelative);
    }

    if (m_life == 0.0f && !HasSpawnFlag(m_spawnflags, SF_BEAM_TEMPORARY)) {
        SetThink(static_cast<BASEPTR>(&CEnvBeam::UpdateThink), 0.0f, CUtlStringToken(), nullptr);
        SetNextThink(CurTime(), CUtlStringToken());
        m_flFireTime = CurTime();

        if (m_pEntity->m_name) {
            if (!HasSpawnFlag(m_spawnflags, SF_BEAM_STARTON)) {
                AddEffects(this, EF_NODRAW);
                m_active = 0;
                SetNextThink(TICK_NEVER_THINK, CUtlStringToken());
            } else {
                m_active = 1;
            }
        }
    } else {
        m_active = 0;
        if (!m_pEntity->m_name || HasSpawnFlag(m_spawnflags, SF_BEAM_STARTON)) {
            SetThink(static_cast<BASEPTR>(&CEnvBeam::StrikeThink), 0.0f, CUtlStringToken(), nullptr);
            SetNextThink(CurTime() + 1.0f, CUtlStringToken());
        }
    }
}
