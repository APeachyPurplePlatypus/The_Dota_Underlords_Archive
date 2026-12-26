#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_explosion.h"

extern CTEExplosion g_Explosion; // server.dll:0x11fb770, payload at 0x11fb7b8.

// src: guess - slot 13 copies and posts TE_ExplosionId unless prediction suppresses it.
void CTempEntsSystem::Explosion(IRecipientFilter& filter, float delay, const CMsgTEExplosion& explosion) {
    if (SuppressTE(filter))
        return;

    auto& msg = g_Explosion.m_Msg;
    if (&explosion != &msg) {
        msg.Clear();
        msg.MergeFrom(explosion);
    }

    auto* events = g_pGameEventSystem;
    auto* message = g_pExplosionEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, true, &filter, message, &msg, sizeof(msg));
}
