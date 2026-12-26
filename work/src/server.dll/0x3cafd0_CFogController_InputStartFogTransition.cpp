// src: str "InputStartFogTransition" (server.dll:0x0537a0); Source SDK game/server/fogcontroller.cpp
//      CFogController::InputStartFogTransition.
#include "include/w164_fog_controller.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(fogparams_t, lerptime)

void FogController_SetLerpValues(); // src: server.dll:0x3cb0e0 (CFogController::SetLerpValues, a think function)

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// server.dll:0x3cafd0 (257 B)
void CFogController::InputStartFogTransition(inputdata_t& data) {
    SetThink(&FogController_SetLerpValues, 0.0f, nullptr, nullptr);

    // schema: lerptime and duration are float32; the shared fogparams_t declares their raw words
    float& lerptime = reinterpret_cast<float&>(m_fog.lerptime);
    const float& duration = reinterpret_cast<const float&>(m_fog.duration);
    SetNetworkVar<fogparams_t_NetworkVar_lerptime>(lerptime, static_cast<float>(CurTime() + duration + 0.1));
    SetNextThink(CurTime() + duration, nullptr);
}
