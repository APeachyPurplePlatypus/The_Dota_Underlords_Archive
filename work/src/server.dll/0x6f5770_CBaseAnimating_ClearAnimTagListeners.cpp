// src: guess - server.dll:0x6f5770 clears the registrations made at 0x6f5400.
#include "source2/server_anim_tag_listeners.h"

void CBaseAnimating_ClearAnimTagListeners(CBaseAnimating* entity) {
    entity->m_StatusTags.m_Owner = nullptr;
    entity->m_ClothSettings.m_Delegate.Clear();
    entity->m_Particles.m_Delegate.Clear();
    entity->m_AudioEvents.m_Listener = nullptr;
    entity->m_Footsteps.m_pSound = nullptr;
}
