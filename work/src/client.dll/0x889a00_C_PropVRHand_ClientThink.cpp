// src: RTTI .?AVC_PropVRHand@@ (vtable slot 126, client.dll:0xe97d98); schema m_flHapticPulseTime, m_nHapticPulseInterval;
//      str "vr_haptic_pulse_medium" and the other haptics variables
#include "../../include/source2/client_prop_vr_hand.h"
#include "../../include/source2/client_controller_haptics_manager.h"
#include "../../include/source2/tier1/convar.h"

extern ConVar vr_haptics_single_pulse_duration_min; // src: client.dll:0x116fed0 (constructed with this name)
extern ConVar vr_haptics_single_frame_frequency; // src: client.dll:0x116fff0 (constructed with this name)
extern ConVar vr_haptic_pulse_medium; // src: client.dll:0x1178bf0 (constructed with this name)

// client.dll:0x889a00 (274 B)
void C_PropVRHand::ClientThink() {
    if (m_flHapticPulseTime > ReadClientCurTime()) {
        float flCurTime = ReadClientCurTime();
        if (m_nHapticPulseInterval == 0 || static_cast<int>(m_flHapticPulseTime - flCurTime) % m_nHapticPulseInterval == 0)
            g_ControllerHapticsManager.PlayPulse(m_nHandID, vr_haptics_single_pulse_duration_min.GetFloat(), vr_haptics_single_frame_frequency.GetFloat(), vr_haptic_pulse_medium.GetFloat());
    } else if (m_flHapticPulseTime != 0.0f) {
        m_flHapticPulseTime = 0.0f;
    }
}
