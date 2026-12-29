// src: RTTI (.?AVC_EnvVolumetricFogVolume@@ in client.dll, vtable slot 8: client.dll:0x289b70, 441 B chain);
//      schema C_EnvVolumetricFogVolume (m_vBoxMins +0x4dc, m_vBoxMaxs +0x4e8, m_flStrength +0x4f8,
//      m_nFalloffShape +0x4fc, m_flFalloffExponent +0x500).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/client_env_volumetric_fog_volume.h"
#include "source2/mathlib/vector_inlines.h"

static inline CBaseHandle GetVolFogRefHandle(const CEntityInstance* pEnt) {
    CEntityIdentity* pIdent = pEnt->m_pEntity;
    if (pIdent) {
        uint32_t nHandle = pIdent->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS)
            - static_cast<int32_t>(pIdent->m_flags & 1u);
        uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
            ? CBaseHandle::ENT_ENTRY_MASK
            : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
        return CBaseHandle((static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
    }
    return CBaseHandle();
}

static inline const Vector& GetEntityAbsOrigin(const C_BaseEntity* pEnt) {
    return pEnt->m_pGameSceneNode->GetAbsOrigin();
}

static inline void AddVolumetricFogVolume(
    uint32_t hEnt,
    const Vector& vMins,
    const Vector& vMaxs,
    const Vector& vScale,
    float flStrength,
    float flFalloffExponent,
    bool bSphericalFalloff) {
    IVolumetricFogSceneWorld* pWorld = g_pVolFogRendererMgr->GetActiveSceneWorld();
    if (pWorld) {
        IVolumetricFogSystem* pFogSys = pWorld->GetFogSystem(0);
        if (pFogSys) {
            pFogSys->AddFogVolume(hEnt, vMins, vMaxs, vScale, flStrength, flFalloffExponent, bSphericalFalloff);
        }
    }
}

// client.dll:0x289b70 (38 B head, 441 B 3-chunk chain)
void C_EnvVolumetricFogVolume::PostDataUpdate(DataUpdateType_t updateType) {
    VolFog_BasePostDataUpdate(this, updateType);
    if (updateType == DATA_UPDATE_CREATED) {
        Vector vColor(1.0f, 1.0f, 1.0f);
        AddVolumetricFogVolume(
            GetVolFogRefHandle(this).m_Index,
            m_vBoxMins + GetEntityAbsOrigin(this),
            m_vBoxMaxs + GetEntityAbsOrigin(this),
            vColor,
            m_flStrength,
            m_flFalloffExponent,
            m_nFalloffShape != 0);
    }
}
