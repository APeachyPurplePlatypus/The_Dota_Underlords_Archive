// src: RTTI CDACCS_Combat, client.dll 0x67c130
#include "source2/client_entities.h"
#include "source2/client_game_particle_manager.h"

extern CGameParticleManager* g_pGameParticleManager; // src: client.dll:0x10b2e88

class CMsgCombatEvent;
class CMsgCombatEvent_AttackEvaded;

// src: guess - combat event context, as in the StartGesture handler at 0x67cc40.
struct CombatEvadeContext {
    C_BaseEntity* actor;
    C_BaseEntity* target;
    const CMsgCombatEvent* event;
    const CMsgCombatEvent_AttackEvaded* details;
    float eventTime;
    float elapsed;
};
static_assert(offsetof(CombatEvadeContext, target) == 0x08, "target");
static_assert(offsetof(CombatEvadeContext, elapsed) == 0x24, "elapsed");

class CDACCS_Combat {
public:
    // src: guess - show msg_evade on the target within three ticks of the event.
    void OnAttackEvaded(CombatEvadeContext* context);
};

static void ShowEvadeParticle(CGameParticleManager* manager, C_BaseEntity* target)
{
    CDACParticleCreateInfo info("particles/msg_fx/msg_evade.vpcf", 1, target);
    const int index = manager->m_nNextIndex++;
    manager->CreateParticle(index, info);
    manager->ReleaseParticleIndex(index);
}

void CDACCS_Combat::OnAttackEvaded(CombatEvadeContext* context)
{
    if (context->elapsed <= g_pClientGlobalVars->m_flTickInterval * 3.0f && context->target) {
        ShowEvadeParticle(g_pGameParticleManager, context->target);
    }
}
