// src: public Source SDK game/client/in_camera.cpp CAM_StartMouseMove; bound to the command "+cammousemove" (client.dll:0x4a4e0).
#include "../../include/source2/client_gameplay_concommands.h"

// client.dll:0x82ac50 (254 B)
void CAM_StartMouseMove() {
    // only move the camera with the mouse in third person
    if (g_bThirdPersonActive) {
        if (!g_CamMouseFlags.m_bMouseMove) {
            g_CamMouseFlags.m_bMouseMove = true;
            g_bCamMouseActive = true;
            int32_t x, y;
            g_pClientInputCursor->GetMousePosition(&x, &y, 0);
            Plat_ScreenToWindowCoords(g_pClientEngineCmdWin->GetMainWindow(), &x, &y);
            g_nCamRawMouseX = x;
            g_nCamRawMouseY = y;
            float flSensitivity = GetClientHudScale(-1)->m_flScale;
            if (flSensitivity != 0) {
                g_nCamScaledMouseX = static_cast<int32_t>(static_cast<float>(g_nCamRawMouseX) * flSensitivity);
                g_nCamScaledMouseY = static_cast<int32_t>(static_cast<float>(g_nCamRawMouseY) * flSensitivity);
            } else {
                g_nCamScaledMouseX = g_nCamRawMouseX;
                g_nCamScaledMouseY = g_nCamRawMouseY;
            }
        }
    } else {
        g_CamMouseFlags.m_bMouseMove = false;
        g_bCamMouseActive = false;
    }
}
