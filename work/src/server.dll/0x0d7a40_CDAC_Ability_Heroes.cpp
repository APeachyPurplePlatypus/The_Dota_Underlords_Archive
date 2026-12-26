// src: RTTI (.?AVCDAC_Ability_Hobgen_Explosivo@@, .?AVCDAC_Ability_KeeperOfTheLight_Illuminate@@,
//      .?AVCDAC_Ability_Windrunner_Powershot@@) in server.dll

#include "../../include/source2/server_abilities.h"

// ---- CDAC_Ability_Hobgen_Explosivo ----

// server.dll:0x0ea3d0 (24 B, exact-refs)
bool CDAC_Ability_Hobgen_Explosivo::HasValidTarget() {
    return FindBestTarget() != nullptr;
}

// ---- CDAC_Ability_KeeperOfTheLight_Illuminate ----

// server.dll:0x0f0790 (50 B)
bool CDAC_Ability_KeeperOfTheLight_Illuminate::HasValidCastPosition() {
    Vector vPos = m_vCastPosition;
    return DAC_Vector_IsNotEqual(vPos, g_vecInvalidPosition);
}

// ---- CDAC_Ability_Windrunner_Powershot ----

// server.dll:0x122e70 (209 B)
void CDAC_Ability_Windrunner_Powershot::OnChannelFinish(float flChannelTime) {
    m_flChannelingPower = !(flChannelTime / GetAbilityCastPoint() >= 0.1f)
        ? 0.1f
        : (flChannelTime / GetAbilityCastPoint());
    if (static_cast<int32_t>(static_cast<uint32_t>(m_iLevel) - 1u) < 0) {
        return;
    }
    if (!IsAbilityActivatable()) {
        return;
    }
    if (!DAC_Ability_CanCastCommon(this)) {
        return;
    }
    if (GetMaxCharges() != 0 && GetCurrentCharges() == 0) {
        return;
    }
    if (!CheckCastCondition()) {
        return;
    }
    if (GetMaxCharges() > 0) {
        ConsumeCharge();
    }
    ReleaseChanneledEffect();
}
