#pragma once
#include <stdint.h>

// src: RTTI .?AV?$CUIEvent5@VDACStreetfightID_t@@VUnderlordID_t@@I_NW4EDACLastGameLaunchOrigin@@@panorama@@
class DACStreetfightID_t {
public:
    DACStreetfightID_t() : m_Value(0) {}
    uint32_t m_Value;
};
static_assert(sizeof(DACStreetfightID_t) == 4, "DACStreetfightID_t size");
