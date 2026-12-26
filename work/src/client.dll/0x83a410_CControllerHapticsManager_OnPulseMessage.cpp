// src: registered by CControllerHapticsManager::Init client.dll:0x838400; messages CUserMessageHapticsManagerPulse and
//      CUserMessageHapticsManagerEffect (usermessages.proto); str "CControllerHapticsManager::PlayHapticEffect called with ..."
#include "source2/client_controller_haptics_manager.h"
#include "source2/client_engine_concommands.h"
#include "source2/interfaces/istringtokensystem.h"
#include "usermessages.pb.h"

extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh); // src: imp:vstdlib.dll!RandomInt

inline CVRHapticEffectDesc* CControllerHapticsManager::FindEffect(CUtlStringToken name) const {
    for (int i = 0; i < m_vecEffects.Count(); ++i) {
        if (name.m_nHashCode == m_vecEffects[i]->m_nNameHash)
            return m_vecEffects[i];
    }
    Warning("CControllerHapticsManager::PlayHapticEffect called with non-existant effect %s \n ", GetStringForToken(name));
    return nullptr;
}

// client.dll:0x83a410
bool CControllerHapticsManager::OnPulseMessage(CControllerHapticsManager* pManager, const CUserMessageHapticsManagerPulse& msg) {
    pManager->PlayPulse(msg.hand_id(), msg.effect_duration(), msg.effect_frequency(), msg.effect_amplitude());
    return true;
}

// client.dll:0x83a440
bool CControllerHapticsManager::OnEffectMessage(CControllerHapticsManager* pManager, const CUserMessageHapticsManagerEffect& msg) {
    int32_t nHand = msg.hand_id();
    float flScale = msg.effect_scale();
    CUtlStringToken effectName = {msg.effect_name_hash_code()};
    pManager->PlayHapticEffect(nHand, pManager->FindEffect(effectName), flScale);
    return true;
}

// client.dll:0x83a5d0. Plays the named effect on every device, a random one without an argument. src: str "vr_haptics_play_effect" (registered at 0x04bb10)
void ConCmd_vr_haptics_play_effect(const CCommandContext& ctx, const CCommand& args) {
    if (args.ArgC() > 1) {
        for (int nHand = 0; nHand < 4; ++nHand)
            g_ControllerHapticsManager.PlayHapticEffect(nHand, g_ControllerHapticsManager.FindEffect(MakeStringToken(args.Arg(1))), 1.0f);
    } else {
        int nEffect = RandomInt(0, g_ControllerHapticsManager.m_vecEffects.Count() - 1);
        for (int nHand = 0; nHand < 4; ++nHand)
            g_ControllerHapticsManager.PlayHapticEffect(nHand, g_ControllerHapticsManager.m_vecEffects[nEffect], 1.0f);
    }
}
