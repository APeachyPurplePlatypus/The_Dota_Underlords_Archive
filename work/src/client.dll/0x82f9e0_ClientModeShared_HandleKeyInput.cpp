// src: RTTI .?AVClientModeShared@@ (slot 20); str "messagemode", "say", "messagemode2", "say_team"; public Source SDK
//      game/client/clientmode_shared.cpp ClientModeShared::KeyInput.
#include <string.h>
#include "../../include/source2/clientmode_shared.h"

enum { MM_SAY = 1, MM_SAY_TEAM = 2 };                // Source SDK hud_basechat.h
enum { OBS_MODE_NONE = 0, OBS_MODE_DEATHCAM = 1 };   // Source SDK shareddefs.h

// client.dll:0x82f9e0 (369 B)
int32_t ClientModeShared::HandleKeyInput(int32_t nDown, int32_t nKeyNum, const char* pszBinding)
{
    // Should we start typing a message?
    if (pszBinding && (strcmp(pszBinding, "messagemode") == 0 || strcmp(pszBinding, "say") == 0)) {
        if (nDown)
            StartMessageMode(MM_SAY);
        return 0;
    } else if (pszBinding && (strcmp(pszBinding, "messagemode2") == 0 || strcmp(pszBinding, "say_team") == 0)) {
        if (nDown)
            StartMessageMode(MM_SAY_TEAM);
        return 0;
    }

    // Let game-specific hud elements get a crack at the key input
    if (!HudElementKeyInput(nDown, nKeyNum, pszBinding))
        return 0;

    C_LocalPlayerDispatch* pPlayer = GetActiveLocalPlayer();
    if (pPlayer) {
        // if ingame spectator mode, let spectator input intercept key event here
        if (pPlayer->GetObserverMode() > OBS_MODE_DEATHCAM && !HandleSpectatorKeyInput(nDown, nKeyNum, pszBinding))
            return 0;

        IClientModeWeapon* pWeapon = pPlayer->GetActiveWeapon();
        if (pWeapon)
            return pWeapon->KeyInput(nDown, nKeyNum, pszBinding);
    }

    return 1;
}
