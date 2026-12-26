// src: RTTI .?AVC_BasePlayer@@; public Source SDK (Alien Swarm) game/client/c_baseplayer.cpp, flashlighteffect.cpp.
#include "../../include/source2/client_flashlight_effect.h"

// public SDK name; there it is one manager per split screen player
inline CFlashlightEffectManager& FlashlightEffectManager() {
    static CFlashlightEffectManager s_flashlightEffectManager; // src: client.dll:0x119db50
    return s_flashlightEffectManager;
}

// client.dll:0x7dcee0 (326 B)
void C_BasePlayer::TurnOffFlashlight() {
    if (m_bFlashlightEnabled) {
        FlashlightEffectManager().TurnOffFlashlight();
        m_bFlashlightEnabled = false;
    }
}
