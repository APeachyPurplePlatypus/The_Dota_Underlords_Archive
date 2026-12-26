// src: RTTI (.?AVCDAC_UI_ParticleScenePanel@@, .?AVC_ParticleSystem@@), str "NotificationEffectParticle" (client.dll:0x1b73c0)
// Visitor lambda _Do_call that starts particles on descendant CDAC_UI_ParticleScenePanel panels with class "NotificationEffectParticle".
#include "source2/client_panel_visitors.h"
#include "source2/client_ui_particle_scene_panel.h"

// src: guess - builds the std::function visitor whose _Do_call is client.dll:0x1b73c0
std::function<bool(CDAC_UI_ParticleScenePanel*)> MakeNotificationParticleVisitor() {
    return [](CDAC_UI_ParticleScenePanel* pParticlePanel) -> bool {
        if (pParticlePanel->m_pPanel->HasClass("NotificationEffectParticle")) {
            pParticlePanel->StartParticles();
        }
        return true;
    };
}
