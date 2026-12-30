// src: guess - handles CEntityMessageScreenOverlay for C_EnvScreenEffect.
#include "source2/client_env_screen_effect.h"
#include "source2/client_screen_space_effect_manager.h"
#include "source2/tier1/keyvalues.h"
#include "usermessages.pb.h"

enum ScreenEffectType {
    SCREEN_EFFECT_STUN = 0,
    SCREEN_EFFECT_INTRO = 1,
    SCREEN_EFFECT_GROGGY = 2
};

static void StartEffect(const char* name, KeyValues* keys, float duration, bool canFade) {
    keys->SetFloat("duration", duration);
    if (canFade)
        keys->SetInt("fadeout", 0);
    auto* effects = &g_ScreenSpaceEffectManager;
    effects->EnableScreenSpaceEffectByName(name, keys);
    effects->StartScreenSpaceEffect(name);
}

static void FadeOutEffect(const char* name, const C_EnvScreenEffect* effect, KeyValues* keys) {
    if (!keys)
        return;
    keys->SetFloat("duration", effect->m_flDuration);
    keys->SetInt("fadeout", 1);
    auto* effects = &g_ScreenSpaceEffectManager;
    effects->EnableScreenSpaceEffectByName(name, keys);
}

bool C_EnvScreenEffect::OnScreenOverlay(const CEntityMessageScreenOverlay& message) {
    if (message.start_effect()) {
        KeyValues* keys = new KeyValues("keys");
        if (!keys)
            return true;
        if (m_nType == SCREEN_EFFECT_INTRO)
            StartEffect("episodic_intro", keys, m_flDuration, true);
        else if (m_nType == SCREEN_EFFECT_STUN)
            StartEffect("episodic_stun", keys, m_flDuration, false);
        else if (m_nType == SCREEN_EFFECT_GROGGY)
            StartEffect("ep2_groggy", keys, m_flDuration, true);
        keys->deleteThis();
    } else if (m_nType == SCREEN_EFFECT_INTRO) {
        FadeOutEffect("episodic_intro", this, new KeyValues("keys"));
    } else if (m_nType == SCREEN_EFFECT_STUN) {
        auto* effects = &g_ScreenSpaceEffectManager;
        effects->DisableScreenSpaceEffect("episodic_stun");
    } else if (m_nType == SCREEN_EFFECT_GROGGY) {
        FadeOutEffect("ep2_groggy", this, new KeyValues("keys"));
    }
    return true;
}
