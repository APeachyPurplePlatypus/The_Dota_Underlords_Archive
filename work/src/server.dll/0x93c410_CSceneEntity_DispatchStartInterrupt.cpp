// server.dll:0x93c410 (97 B), CSceneEntity vtable slot 243 at 0xf81db0 + 243 * 8
#include "source2/server_entities.h"

// src: guess - start an interrupt window or honor a pending cancellation
void CSceneEntity::DispatchStartInterrupt()
{
    if (m_bRestoring)
        return;

    if (m_bCancelAtNextInterrupt)
    {
        m_bCancelAtNextInterrupt = false;
        ScenePrintf("%s : canceled via interrupt\n", m_iszSceneFile.String());
        CancelPlayback();
        return;
    }

    ++m_nInterruptCount;
}
