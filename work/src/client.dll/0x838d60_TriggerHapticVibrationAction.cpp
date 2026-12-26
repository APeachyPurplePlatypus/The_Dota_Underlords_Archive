// src: str "CControllerHapticsManager::TriggerHapticVibrationAction %f %f %f" (function name); the interface call at slot 123 takes the
//      arguments of the public OpenVR IVRInput::TriggerHapticVibrationAction.
#include "../../include/source2/client_controller_haptics_manager.h"
#include "../../include/source2/client_engine_concommands.h"
#include "../../include/source2/client_prop_vr_hand.h"

extern CHapticsConVarState* g_pVRHapticsDisable; // src: client.dll:0x1170898, "vr_haptics_disable" (ConVar client.dll:0x1170860)
extern CHapticsConVarState* g_pVRHapticsDebug;   // src: client.dll:0x116fe78, "vr_haptics_debug_fire" (ConVar client.dll:0x116fe40)
extern uint64_t g_ulInvalidActionHandle;         // src: client.dll:0x115c358, guess: name (OpenVR k_ulInvalidActionHandle)

// client.dll:0x838d60 (311 B)
void CControllerHapticsManager::TriggerHapticVibrationAction(uint64_t action, float /*fStartSecondsFromNow*/, float flDuration, float flFrequency, float flAmplitude,
                                                             uint64_t ulRestrictToDevice) {
    if (g_pVRHapticsDisable->m_nIntValue || action == g_ulInvalidActionHandle)
        return;
    if (!g_pVRSystemB || !g_pVRSystemB->IsActive() || !g_pVRSystemB->v15())
        return;
    if (g_pVRHapticsDebug->m_nIntValue) {
        Msg("CControllerHapticsManager::TriggerHapticVibrationAction %f %f %f \n", flDuration, flFrequency, flAmplitude);
        if (flDuration == 0.0f || flFrequency == 0.0f || flAmplitude == 0.0f)
            Msg("CControllerHapticsManager::TriggerHapticVibrationAction STOPPED \n");
    }
    g_pVRSystemB->TriggerHapticVibrationAction(action, 0.0f, flDuration, flFrequency, flAmplitude, ulRestrictToDevice);
}
