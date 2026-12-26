#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_move_helper.h"

// src: RTTI - CMoveHelperServer, slot 9 (server.dll:0x897930).
// src: guess - IMoveHelper::PlayerSetAnimation forwards the animation only for a player host.
void CMoveHelperServer::PlayerSetAnimation(int animation) {
    if (m_pHostPlayer && m_pHostPlayer->IsPlayer())
        static_cast<CBasePlayer*>(m_pHostPlayer)->SetAnimation(animation);
}
