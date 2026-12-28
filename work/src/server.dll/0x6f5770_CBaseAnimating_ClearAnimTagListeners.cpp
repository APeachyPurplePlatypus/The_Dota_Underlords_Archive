// src: guess - server.dll:0x6f5770 clears the registrations made at 0x6f5400.
#include "source2/server_anim_tag_listeners.h"

void CBaseAnimating_ClearAnimTagListeners(CBaseAnimating* pEntity) {
    auto& tags = reinterpret_cast<BaseAnimatingOutputAndTags&>(pEntity->m_OnIgnite);
    tags.m_Status.m_Owner = nullptr;
    tags.m_ClothSettings.m_Delegate.Clear();
    tags.m_Particle.m_Delegate.Clear();
    tags.m_Audio.m_Registration = nullptr;
    tags.m_FootstepLanded.m_pSound = nullptr;
}
