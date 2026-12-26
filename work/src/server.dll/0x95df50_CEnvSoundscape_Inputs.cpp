// src: str "InputEnable" / "InputDisable" / "InputToggleEnabled" (CEnvSoundscape data description names the three
//      bodies); Source SDK game/server/soundscape.cpp CEnvSoundscape::InputEnable / InputDisable / InputToggleEnabled.
#include "../../include/source2/server_env_soundscape.h"

// server.dll:0x95df50 (51 B)
void CEnvSoundscape::InputEnable(inputdata_t& inputdata)
{
    if (!IsEnabled()) {
        Enable();
    }
}

// server.dll:0x95df90 (51 B)
void CEnvSoundscape::InputDisable(inputdata_t& inputdata)
{
    if (IsEnabled()) {
        Disable();
    }
}

// server.dll:0x95dfd0 (64 B)
void CEnvSoundscape::InputToggleEnabled(inputdata_t& inputdata)
{
    if (IsEnabled()) {
        Disable();
    } else {
        Enable();
    }
}
