// client.dll:0x8c1690 C_TempEntsSystem::Explosion, slot 13
// src: RTTI .?AVC_TempEntsSystem@@; the callees are CMsgTEExplosion::Clear (0x585c20), CMsgTEExplosion::MergeFrom (0x586cc0) and the handler that
//      CTEExplosion::Init registers (0x8ced10); server class at server.dll:0xa59300.
#include "source2/tempents_system.h"
#include "source2/client_temp_entities.h"

extern CTEExplosion g_TEExplosion; // client.dll:0x10c8a30

void C_TempEntsSystem::Explosion(IRecipientFilter& filter, float delay, const CMsgTEExplosion& explosion) {
    if (SuppressTE(filter))
        return;

    CMsgTEExplosion& msg = g_TEExplosion.m_Msg;
    if (&explosion != &msg) {
        msg.Clear();
        msg.MergeFrom(explosion);
    }
    g_TEExplosion.OnMessage(msg);
}
