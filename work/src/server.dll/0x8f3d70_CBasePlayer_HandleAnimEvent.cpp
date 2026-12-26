// src: public Source SDK game/server/player.cpp CBasePlayer::HandleAnimEvent.
#include "source2/server_combat_weapon.h"
#include "source2/server_anim_event.h"

// server.dll:0x8f3d70 (194 B)
void CBasePlayer::HandleAnimEvent(animevent_t* pEvent) {
    if (pEvent->type & AE_TYPE_NEWEVENTSYSTEM) {
        if (pEvent->event == AE_RAGDOLL) {
            // Convert to ragdoll immediately
            CreateRagdollEntity();
            BecomeRagdollOnClient(vec3_origin);

            // Force the player to start death thinking
            Entity_SetThink(this, static_cast<BASEPTR>(&CBasePlayer::PlayerDeathThink), 0.0f, ThinkContextToken(), nullptr);
            Entity_SetNextThink(this, CurTime() + 0.1f, ThinkContextToken());
            return;
        }
    }

    CBaseAnimating::HandleAnimEvent(pEvent);
}
