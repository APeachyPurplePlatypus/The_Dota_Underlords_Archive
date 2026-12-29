// src: RTTI .?AVC_BasePlayer@@ (client.dll vtable 0xe60fb0) slot 86; public Source SDK game/client/c_baseplayer.cpp C_BasePlayer::OnDataChanged
#include "../../include/source2/client_entities.h"
#include "../../include/source2/client_entity_handle_lookup.h"
#include "../../include/source2/client_fog_controller.h"
#include "../../include/source2/client_soundscape_system.h"
#include "../../include/source2/interfaces/ivengineclient2.h"

static inline bool IsLocalPlayerEntity(C_BaseEntity* pEntity) {
    return pEntity && pEntity->IsPlayer() && static_cast<C_BasePlayer*>(pEntity)->m_bIsLocalPlayer;
}

static inline float FogFloat(const uint32_t& rawField) {
    return *reinterpret_cast<const float*>(&rawField);
}

// client.dll:0x7dba00 (684 B)
void C_BasePlayer::OnDataChanged(DataUpdateType_t updateType) {
    if (IsLocalPlayerEntity(this)) {
        m_bPredictionEligible = true;
    }

    BaseAnimatingOnDataChanged(updateType);

    if (!IsLocalPlayerEntity(this)) {
        return;
    }

    if (m_nSplitScreenSlot == 0) {
        g_pEngineClient->GetClientViewMatrices(m_Local.m_chAreaBits, m_Local.m_chAreaPortalBits);
    }

    g_pSoundscapeSystem->UpdateAudioParams(m_Local.m_audio);

    C_BaseEntity* pFogEnt = ClientSystemEntityFromHandle(m_PlayerFog.m_hCtrl.Get());
    if (ClientEntityFromHandle(m_hOldFogController) != pFogEnt) {
        C_FogController* pFogController = static_cast<C_FogController*>(ClientSystemEntityFromHandle(m_PlayerFog.m_hCtrl.Get()));
        if (pFogController) {
            const fogparams_t& newFog = pFogController->m_fog;
            m_PlayerFog.m_OldColor.SetRawColor(m_CurrentFog.colorPrimary);
            m_PlayerFog.m_flOldStart = FogFloat(m_CurrentFog.start);
            m_PlayerFog.m_flOldEnd = FogFloat(m_CurrentFog.end);
            m_PlayerFog.m_flOldMaxDensity = FogFloat(m_CurrentFog.maxdensity);
            m_PlayerFog.m_flOldHDRColorScale = FogFloat(m_CurrentFog.HDRColorScale);
            m_PlayerFog.m_flOldFarZ = m_CurrentFog.farz;

            m_PlayerFog.m_NewColor.SetRawColor(newFog.colorPrimary);
            m_PlayerFog.m_flNewStart = FogFloat(newFog.start);
            m_PlayerFog.m_flNewEnd = FogFloat(newFog.end);
            m_PlayerFog.m_flNewMaxDensity = FogFloat(newFog.maxdensity);
            m_PlayerFog.m_flNewHDRColorScale = FogFloat(newFog.HDRColorScale);
            m_PlayerFog.m_flNewFarZ = newFog.farz;

            m_PlayerFog.m_flTransitionTime = (updateType == DATA_UPDATE_CREATED) ? -1.0f : ReadClientFrameTime();
            m_CurrentFog = newFog;
            RefreshLocalPlayer();
        }
    }

    NotifyViewModels();
}
