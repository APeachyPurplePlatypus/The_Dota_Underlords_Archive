// src: RTTI .?AVCDAC_UI_ParticleScenePanel@@, .?AVC_ParticleSystem@@ (dynamic_cast from .?AVC_BaseEntity@@)
#include "source2/client_ui_particle_scene_panel.h"

// client.dll:0x1a4320
void CDAC_UI_ParticleScenePanel::RestartScene() {
    OnSceneLoaded();
    if (m_bStartPending)
        StartParticles();
}
