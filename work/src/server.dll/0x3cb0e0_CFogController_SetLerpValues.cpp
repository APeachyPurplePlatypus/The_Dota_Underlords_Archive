// src: RTTI (.?AVCFogController@@); str "SetLerpValues" (Source SDK game/server/fogcontroller.cpp
//      CFogController::SetLerpValues); server.dll:0x3cb0e0 (535 B), server twin of client.dll:0x28b080.
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(fogparams_t, start)
NETWORK_VAR_CHANGER(fogparams_t, end)
NETWORK_VAR_CHANGER(fogparams_t, maxdensity)
NETWORK_VAR_CHANGER(fogparams_t, lerptime)

template <class Changer, class Type>
inline const Type& SetNetworkVarRef(Type& var, const Type& val) {
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
    return var;
}

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

enum {
    FOG_CONTROLLER_COLOR_PRIMARY = 1 << 0,
    FOG_CONTROLLER_COLOR_SECONDARY = 1 << 1,
    FOG_CONTROLLER_START = 1 << 2,
    FOG_CONTROLLER_END = 1 << 3,
    FOG_CONTROLLER_MAXDENSITY = 1 << 4,
    FOG_CONTROLLER_SKYBOX_FOG_FACTOR = 1 << 5,
};

class CFogController : public CBaseEntity {
public:
    void SetLerpValues(); // src: Source SDK fogcontroller.cpp, server.dll:0x3cb0e0

    fogparams_t m_fog;           // +0x440
    bool m_bUseAngles;           // +0x4a0
    int32_t m_iChangedVariables; // +0x4a4
};
static_assert(offsetof(CFogController, m_fog) == 0x440, "CFogController::m_fog");
static_assert(offsetof(CFogController, m_iChangedVariables) == 0x4a4, "CFogController::m_iChangedVariables");
static_assert(sizeof(CFogController) == 0x4a8, "CFogController size");

// server.dll:0x3cb0e0 (535 B)
void CFogController::SetLerpValues() {
    if (m_iChangedVariables & FOG_CONTROLLER_COLOR_PRIMARY) {
        m_fog.colorPrimary = m_fog.colorPrimaryLerpTo;
    }
    if (m_iChangedVariables & FOG_CONTROLLER_COLOR_SECONDARY) {
        m_fog.colorSecondary = m_fog.colorSecondaryLerpTo;
    }
    if (m_iChangedVariables & FOG_CONTROLLER_START) {
        SetNetworkVarRef<fogparams_t_NetworkVar_start>(
            reinterpret_cast<float&>(m_fog.start),
            reinterpret_cast<const float&>(m_fog.startLerpTo));
    }
    if (m_iChangedVariables & FOG_CONTROLLER_END) {
        SetNetworkVarRef<fogparams_t_NetworkVar_end>(
            reinterpret_cast<float&>(m_fog.end),
            reinterpret_cast<const float&>(m_fog.endLerpTo));
    }
    if (m_iChangedVariables & FOG_CONTROLLER_MAXDENSITY) {
        SetNetworkVarRef<fogparams_t_NetworkVar_maxdensity>(
            reinterpret_cast<float&>(m_fog.maxdensity),
            reinterpret_cast<const float&>(m_fog.maxdensityLerpTo));
    }
    if (m_iChangedVariables & FOG_CONTROLLER_SKYBOX_FOG_FACTOR) {
        m_fog.skyboxFogFactor = m_fog.skyboxFogFactorLerpTo;
    }

    m_iChangedVariables = 0;
    SetNetworkVarRef<fogparams_t_NetworkVar_lerptime>(
        reinterpret_cast<float&>(m_fog.lerptime),
        CurTime());
}
