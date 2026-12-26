// src: RTTI CDACCS_Combat, client.dll 0x67c090
#include "source2/client_entities.h"
#include "source2/client_game_particle_manager.h"

extern CGameParticleManager* g_pGameParticleManager; // src: client.dll:0x10b2e88

class CMsgCombatEvent;
class CMsgCombatEvent_AttackMissed;

// src: guess - combat event context, as in the StartGesture handler at 0x67cc40.
struct CombatMissContext {
    C_BaseEntity* actor;
    C_BaseEntity* target;
    const CMsgCombatEvent* event;
    const CMsgCombatEvent_AttackMissed* details;
    float eventTime;
    float elapsed;
};
static_assert(offsetof(CombatMissContext, target) == 0x08, "target");
static_assert(offsetof(CombatMissContext, elapsed) == 0x24, "elapsed");

class CDACCS_Combat {
public:
    // src: guess - show msg_miss on the target within three ticks of the event.
    void OnAttackMissed(CombatMissContext* context);
};

// src: guess - create a one-shot particle and release its index.
static void ShowMissParticle(CGameParticleManager* manager, C_BaseEntity* target)
{
    CDACParticleCreateInfo info("particles/msg_fx/msg_miss.vpcf", 1, target);
    const int index = manager->m_nNextIndex++;
    manager->CreateParticle(index, info);
    manager->ReleaseParticleIndex(index);
}

void CDACCS_Combat::OnAttackMissed(CombatMissContext* context)
{
    if (context->elapsed <= g_pClientGlobalVars->m_flTickInterval * 3.0f && context->target) {
        ShowMissParticle(g_pGameParticleManager, context->target);
    }
}
