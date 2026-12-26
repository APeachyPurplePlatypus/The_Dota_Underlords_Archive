#pragma once
// Moved here unchanged from base_light_probe_volume.h, which includes this file.
#include "mathlib/vector.h"

// Light from the six axis directions at one point.
struct AmbientCube_t {
    enum { SIDE_COUNT = 6 };
    Vector m_vColors[SIDE_COUNT];
};
static_assert(sizeof(AmbientCube_t) == 0x48, "AmbientCube_t size");
