// src: public Source SDK game/server/colorcorrectionvolume.cpp CColorCorrectionVolume::ThinkFunc.
#define GAME_DLL
#include "source2/server_color_correction_volume.h"
#include "source2/networkvar_plain_member.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"

NETWORK_VAR_CHANGER(CColorCorrectionVolume, m_Weight)
using WeightChanger = CColorCorrectionVolume_NetworkVar_m_Weight;

// server.dll:0x809240 (505 B)
void CColorCorrectionVolume::ThinkFunc() {
    if (!m_bEnabled) {
        SetNetworkVar<WeightChanger>(m_Weight, 0.0f);
    } else {
        if (m_LastEnterTime > m_LastExitTime) {
            if (m_Weight < 1.0f) {
                float dt = CurTime() - m_LastEnterTime;
                float weight = m_LastEnterWeight + dt / ((1.0f - m_LastEnterWeight) * m_FadeDuration);
                if (weight > 1.0f)
                    weight = 1.0f;

                SetNetworkVar<WeightChanger>(m_Weight, weight);
            }
        } else {
            if (m_Weight > 0.0f) {
                float dt = CurTime() - m_LastExitTime;
                float weight = (1.0f - m_LastExitWeight) + dt / (m_LastExitWeight * m_FadeDuration);
                if (weight > 1.0f)
                    weight = 1.0f;

                SetNetworkVar<WeightChanger>(m_Weight, 1.0f - weight);
            }
        }
    }

    Entity_SetNextThink(this, CurTime() + 0.01f, ThinkContextToken());
}
