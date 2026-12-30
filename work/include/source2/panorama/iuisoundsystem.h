#pragma once
// panorama::IUISoundSystem (returned by IUIEngine slot 21 UISoundSystem()).
// src: slot 1 as in client_dac_postgame.h (client.dll:0x0d67f0 passes "UL_UI.PostGame_PaperSpin", 2, 1.0f, 0.5f, 1.0f);
//      client.dll:0x19fee0 passes "DAC_UI.Scoreboard_Opp_levelup" with the same numbers. guess: names

#include <stdint.h>

namespace panorama {

class IUISoundSystem {
public:
    virtual void Unk_00() = 0; // slot 0 (+0x00) (placeholder)
    virtual uint64_t PlaySound(const char* pszSound, uint8_t nSoundType, float flVolume, float flPitch, float flParam5) = 0; // slot 1 (+0x08) guess: parameter names; the result is a sound handle (client.dll:0xb9dec1 passes it to slot 3)
    virtual void Unk_02() = 0; // slot 2 (+0x10) (placeholder)
    virtual void Unk_03(uint64_t hSound, float flValue) = 0; // slot 3 (+0x18) (placeholder; client.dll:0xb9dec1 passes 0.4f)
    virtual void VolumeRampSoundSample(uint64_t hSound, float flVolumeTarget, float flTransitionSeconds) = 0; // slot 4 (+0x20) guess: name (public panorama iuisoundsystem.h)
    virtual float GetMovieVolume(bool bUnk) = 0; // slot 5 (+0x28) guess: name (client.dll:0xb55a55, 0xbb11c4)
};

} // namespace panorama
