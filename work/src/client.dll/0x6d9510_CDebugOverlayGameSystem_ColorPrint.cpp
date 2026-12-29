#define SOURCE2_NO_GLOBAL_NEW
#include "source2/debug_overlay_game_system.h"
#include "source2/server_convar_ref.h"

// src: str "cl_screenmessage_notifytime" (client.dll:0x0399e0), "screenmessage_notifytime" (server.dll:0x062290)
extern ConVar screenmessage_notifytime;

// src: RTTI CDebugOverlayGameSystem, IConsoleDisplayFunc::ColorPrint
void CDebugOverlayGameSystem::ColorPrint(const ColorRGBA_t& color, const char* message) {
    if (!g_pDebugOverlay)
        return;

    ConVarRef developer("developer");
    if (developer.GetInt() > 0) {
        IDebugOverlay* overlay = g_pDebugOverlay;
        overlay->AddTextOverlayMessage(message, screenmessage_notifytime.GetFloat(),
                                       ColorRGBA_t(color.r, color.g, color.b, color.a));
    }
}
