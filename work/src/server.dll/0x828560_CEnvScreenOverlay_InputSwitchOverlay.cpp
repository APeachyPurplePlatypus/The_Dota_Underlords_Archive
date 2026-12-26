// src: RTTI CEnvScreenOverlay; str "env_screenoverlay %s has no overlays to display.\n"; datadesc "InputSwitchOverlay"
//      (Source SDK env_screenoverlay.cpp)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include <stdlib.h>
#include "include/w167_env_screen_overlay.h"

// server.dll:0x828560
void CEnvScreenOverlay::InputSwitchOverlay(CEntityInputData& inputdata) {
    int iNewOverlay = abs(InputValueInt(inputdata.m_Value) - 1);
    if (!m_iszOverlayNames[iNewOverlay].m_pString) {
        Warning("env_screenoverlay %s has no overlays to display.\n", STRING(GetEntityName(m_pEntity)));
        return;
    }
    m_iDesiredOverlay = iNewOverlay;
    m_flStartTime = (!gpGlobals) ? 0.0f : gpGlobals->GetCurTime();
}
