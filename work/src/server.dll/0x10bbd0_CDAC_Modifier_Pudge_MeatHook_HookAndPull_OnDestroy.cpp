// src: RTTI CDAC_Modifier_Pudge_MeatHook_HookAndPull, server.dll slot 71
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_particlemgr.h"

class CDAC_Modifier_Pudge_MeatHook_HookAndPull : public CDAC_Modifier {
public:
    void OnDestroy() override;

    // src: str "damage", "hook_speed", "destination" in server.dll:0x10b3f0
    int m_nDamage;
    int m_nHookSpeed;
    Vector m_vecDestination;
    Vector m_vecPosition; // src: guess - updated at 0x10ae03 before computing distance to destination
    bool m_bReturning;    // src: guess - phase flag tested at 0x10ad79
    ParticleIndex_t m_nHookFX; // src: str "pudge_meathook.vpcf", stored at 0x10b894
};

static_assert(offsetof(CDAC_Modifier_Pudge_MeatHook_HookAndPull, m_nHookFX) == 0x864, "hook particle index");

// src: guess - modifier teardown, slot 71
void CDAC_Modifier_Pudge_MeatHook_HookAndPull::OnDestroy()
{
    g_pDACParticleManager->DestroyParticle(m_nHookFX, false);
    GetModifierParent(this)->ClearCurrentEnemy();
}
