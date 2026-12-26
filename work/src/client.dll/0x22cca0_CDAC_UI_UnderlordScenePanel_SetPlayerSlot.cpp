// src: RTTI (.?AVCDAC_UI_UnderlordScenePanel@@, client.dll:0x22cca0)
// Clears the current underlord portrait entity and assigns the new player slot on CDAC_UI_UnderlordScenePanel.
#include "include/w193_entity_lookup.h"
#include "source2/client_beam.h"
#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/client_player_slot.h"

// src: guess - CDAC_UI_UnderlordScenePanel::SetPlayerSlot (client.dll:0x22cca0)
void CDAC_UI_UnderlordScenePanel_SetPlayerSlot(CDAC_UI_UnderlordScenePanel* pSelf, PlayerSlot_t nPlayerSlot) {
    if (pSelf->m_bField88 != nPlayerSlot.m_nSlot) {
        if (C_BaseEntity* pShownUnderlord = EntityFromHandle(pSelf->m_hUnderlord)) {
            auto* pParticles = static_cast<CBeamParticleProperty*>(static_cast<void*>(pShownUnderlord->m_Particles));
            pParticles->StopEmissionAndDestroyImmediately(nullptr);
            UTIL_Remove(EntityFromHandle(pSelf->m_hUnderlord));
            pSelf->m_hUnderlord = CBaseHandle();
        }
        pSelf->m_nUnderlordID.m_Value = 0;
        pSelf->m_bField88 = nPlayerSlot.m_nSlot;
        pSelf->m_bLayoutTraversed = true;
    }
}
