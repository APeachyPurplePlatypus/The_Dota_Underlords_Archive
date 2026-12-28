#pragma once
// src: expanded in client.dll:0xcbf30, 0xcd130 (twice) and 0xcd3d0 (twice). guess: names
#include "source2/client_beam_particle_property.h"
#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/client_entity_handle_lookup.h"

// The panel loads this underlord anew; the entity it showed before goes away.
inline void ShowUnderlord(CDAC_UI_UnderlordScenePanel* pScenePanel, UnderlordID_t unUnderlordID) {
    C_BaseEntity* pUnderlord = ClientEntityFromHandle(pScenePanel->m_hUnderlord);
    if (pUnderlord && !pScenePanel->m_bField90) {
        static_cast<CBeamParticleProperty*>(static_cast<void*>(pUnderlord->m_Particles))->StopEmissionAndDestroyImmediately(nullptr);
        UTIL_Remove(ClientEntityFromHandle(pScenePanel->m_hUnderlord));
        pScenePanel->m_hUnderlord = CBaseHandle();
    }
    pScenePanel->m_bField88 = false;
    pScenePanel->m_nUnderlordID = unUnderlordID;
    pScenePanel->m_bLayoutTraversed = true;
}
