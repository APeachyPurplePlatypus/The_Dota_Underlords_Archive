// src: RTTI .?AVCVoiceStatus@@ (CAutoGameSystem slot 4 -> client.dll:0x8ad4a0); the hook list is the one of CViewEffects and
//      CBaseCameraManager (gamemessage_hooks.h).
#include "../../include/source2/client_voice_status.h"

// client.dll:0x8ad4a0 (314 B)
void CVoiceStatus::GameShutdown(const EventGameShutdown_t& msg)
{
    m_MessageHooks.Shutdown();

    for (int i = 0; i < VOICE_STATUS_SLOTS; i++) {
        m_bTalking[i] = false;
        m_bLoopbackTalking[i] = false;
        m_LoopbackTimer[i].Invalidate();
    }
}
