#pragma once
// Keys of the balance collections. A default constructed key is the id that no definition may have.
// src: the constants that CDACGameManager::Init (host.dll:0x1c2100) and the set loaders (host.dll:0x1c8b70..0x1ca9a0) pass: 0 or -1
// guess: the class names, after DACAbilityID_t and DACStreetfightID_t (both from RTTI)
#include <stdint.h>

#include "client_dac_streetfight_id.h"
#include "dac_shareddefs.h"
#include "panorama_event_arglist_types.h"

class DACSynergyID_t {
public:
    DACSynergyID_t() : m_Value(0) {}
    int32_t m_Value;
};

class DACWaveID_t {
public:
    DACWaveID_t() : m_Value(0) {}
    int32_t m_Value;
};

class DACUnitID_t {
public:
    DACUnitID_t() : m_Value(0) {}
    int32_t m_Value;
};

class DACUnderlordBuildID_t {
public:
    DACUnderlordBuildID_t() : m_nLow(0), m_nHigh(0) {}
    uint32_t m_nLow;
    int32_t m_nHigh;
};

class DACBotID_t {
public:
    DACBotID_t() : m_Value(0) {}
    int32_t m_Value;
};

class DACBotDifficultyID_t {
public:
    DACBotDifficultyID_t() : m_Value(-1) {}
    int32_t m_Value;
};

class DACBotPersonalityID_t {
public:
    DACBotPersonalityID_t() : m_Value(-1) {}
    int32_t m_Value;
};
