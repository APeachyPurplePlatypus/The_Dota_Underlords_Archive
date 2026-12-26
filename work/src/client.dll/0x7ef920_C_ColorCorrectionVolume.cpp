// src: RTTI (.?AVC_ColorCorrectionVolume@@ in client.dll:0x7ef920, 0x7efc80, 0x7efce0)
// Reconstructed C_ColorCorrectionVolume methods: UpdateOnRemove, EnterVolume, ExitVolume.

#include "../../include/source2/client_color_correction_volume.h"

static inline uint32_t GetColorCorrRefHandle(const CEntityInstance* pEnt) {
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

static inline int32_t FindColorCorrVolume(const CColorCorrVolumeList& list, const C_ColorCorrectionVolume* pVol) {
    for (int32_t i = 0; i < list.m_Size; ++i) {
        if (list.m_pElements[i] == pVol) {
            return i;
        }
    }
    return -1;
}

void C_ColorCorrectionVolume::UpdateOnRemove() {
    if (m_CCHandle && g_pColorCorrectionMgr) {
        g_pColorCorrectionMgr->RemoveColorCorrection(m_CCHandle);
    }

    int32_t nFound = FindColorCorrVolume(g_ColorCorrVolumes, this);
    if (nFound != -1 && g_ColorCorrVolumes.m_Size > 0) {
        if (nFound != g_ColorCorrVolumes.m_Size - 1) {
            g_ColorCorrVolumes.m_pElements[nFound] = g_ColorCorrVolumes.m_pElements[g_ColorCorrVolumes.m_Size - 1];
        }
        --g_ColorCorrVolumes.m_Size;
    }

    if (m_bGlowRegistered) {
        uint32_t hEnt = GetColorCorrRefHandle(this);
        if (g_pColorCorrGlowSys) {
            g_pColorCorrGlowSys->UnregisterEntity(hEnt);
        }
    }
    ColorCorr_BaseUpdateOnRemove(this);
}

void C_ColorCorrectionVolume::EnterVolume() {
    float flCurTime = ReadClientCurTime();
    m_LastEnterWeight = m_Weight;
    m_LastEnterTime = flCurTime;
}

void C_ColorCorrectionVolume::ExitVolume() {
    float flCurTime = ReadClientCurTime();
    m_LastExitWeight = m_Weight;
    m_LastExitTime = flCurTime;
}
