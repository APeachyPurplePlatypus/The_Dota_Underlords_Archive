#pragma once
// src: schema fogparams_t (client.dll), public Source SDK playernet_vars.h (names, order)

#include <stddef.h>
#include <stdint.h>

// The members of fogparams_t that follow its network vtable. The view code takes a pointer to this part:
// client.dll:0x8aaa93 passes GetFogParams() + 8 to 0x8ab2a0 and 0x8ab430, whose offsets are all 8 less than
// the schema offsets. guess: type name; member names are the schema's
struct FogValues_t {
    float dirPrimary[3];            // +0x00 schema +0x08
    uint32_t colorPrimary;          // +0x0c
    uint32_t colorSecondary;        // +0x10
    uint32_t colorPrimaryLerpTo;    // +0x14
    uint32_t colorSecondaryLerpTo;  // +0x18
    float start;                    // +0x1c
    float end;                      // +0x20
    float farz;                     // +0x24
    float maxdensity;               // +0x28
    float exponent;                 // +0x2c
    float HDRColorScale;            // +0x30
    float skyboxFogFactor;          // +0x34
    float skyboxFogFactorLerpTo;    // +0x38
    float startLerpTo;              // +0x3c
    float endLerpTo;                // +0x40
    float maxdensityLerpTo;         // +0x44
    float lerptime;                 // +0x48
    float duration;                 // +0x4c
    bool enable;                    // +0x50
    bool blend;                     // +0x51
};
static_assert(offsetof(FogValues_t, start) == 0x1c, "FogValues_t::start");
static_assert(offsetof(FogValues_t, startLerpTo) == 0x3c, "FogValues_t::startLerpTo");
static_assert(offsetof(FogValues_t, lerptime) == 0x48, "FogValues_t::lerptime");
static_assert(offsetof(FogValues_t, blend) == 0x51, "FogValues_t::blend");
