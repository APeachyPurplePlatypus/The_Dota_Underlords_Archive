// src: RTTI (.?AVC_EnvScreenEffect@@ in client.dll:0x7f6400)
// Reconstructed C_EnvScreenEffect::UpdateOnRemove.

#include "../../include/source2/client_env_screen_effect.h"

void C_EnvScreenEffect::UpdateOnRemove() {
    ScreenEffect_BaseUpdateOnRemove(this);
    CScreenEffectDelegate del;
    del.m_pfnCallback = &ScreenEffect_OnCallback;
    del.m_pObj = ScreenEffect_GetDelegateTarget(this);
    g_pScreenEffectMgr->UnregisterEffect(0, &del, g_pScreenEffectCtx);
}
