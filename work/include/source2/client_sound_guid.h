#pragma once
// The handle of a playing sound event, passed by value in one register. guess: every name.
// src: client.dll:0x185d10 (hud member +0x1b4, given to the sound system's slot 66)
#include <stdint.h>

struct CWorldMapSoundGuid {
    uint32_t m_nGuid;
};
