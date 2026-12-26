// src: RTTI (.?AVC_EnvVolumetricFogVolume@@ in client.dll:0x289a80, 0x289d30)
// Reconstructed C_EnvVolumetricFogVolume methods: OnPreSpawn, UpdateOnRemove.

#include "../../include/source2/client_env_volumetric_fog_volume.h"

void C_EnvVolumetricFogVolume::OnPreSpawn(CEntityKeyValues* pKV) {
    VolFog_EntityPreSpawn(this, pKV);
    Spawn(pKV);
    bool bActive = !m_bStartDisabled;
    if (m_bActive != bActive) {
        m_bActive = bActive;
    }
}

static inline uint32_t GetVolFogRefHandle(const CEntityInstance* pEnt) {
    CEntityIdentity* pIdent = pEnt->m_pEntity;
    if (pIdent) {
        uint32_t nHandle = pIdent->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS)
            - static_cast<int32_t>(pIdent->m_flags & 1u);
        uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
            ? CBaseHandle::ENT_ENTRY_MASK
            : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
        return (static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry;
    }
    return CBaseHandle::INVALID_EHANDLE_INDEX;
}

void C_EnvVolumetricFogVolume::UpdateOnRemove() {
    VolFog_BaseUpdateOnRemove(this);
    uint32_t hEnt = GetVolFogRefHandle(this);
    IVolumetricFogSceneWorld* pWorld = g_pVolFogRendererMgr->GetActiveSceneWorld();
    if (pWorld) {
        IVolumetricFogSystem* pFogSys = pWorld->GetFogSystem(0);
        if (pFogSys) {
            pFogSys->RemoveFogVolume(hEnt);
        }
    }
}
