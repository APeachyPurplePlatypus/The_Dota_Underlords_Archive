// src: RTTI (.?AUfogparams_t@@), schema fogparams_t (sizeof 0x60), public Source SDK playernet_vars.h
// server.dll:0x3d5300 (875 B) - fogparams_t::operator=

#include <stddef.h>
#include <stdint.h>
#define GAME_DLL
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib/vector.h"
#include "source2/networkvar.h"

struct fogparams_t {
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);
    virtual void OnNetworkStateChangedUnused1();
    virtual void OnNetworkStateChangedUnused2();

    typedef fogparams_t ThisClass;
    CNetworkVar(Vector, dirPrimary);
    CNetworkVar(uint32_t, colorPrimary);
    CNetworkVar(uint32_t, colorSecondary);
    CNetworkVar(uint32_t, colorPrimaryLerpTo);
    CNetworkVar(uint32_t, colorSecondaryLerpTo);
    CNetworkVar(float, start);
    CNetworkVar(float, end);
    CNetworkVar(float, farz);
    CNetworkVar(float, maxdensity);
    CNetworkVar(float, exponent);
    CNetworkVar(float, HDRColorScale);
    CNetworkVar(float, skyboxFogFactor);
    CNetworkVar(float, skyboxFogFactorLerpTo);
    CNetworkVar(float, startLerpTo);
    CNetworkVar(float, endLerpTo);
    CNetworkVar(float, maxdensityLerpTo);
    CNetworkVar(float, lerptime);
    CNetworkVar(float, duration);
    CNetworkVar(bool, enable);
    CNetworkVar(bool, blend);
    CNetworkVar(bool, m_bNoReflectionFog);
    bool m_bPadding;

    fogparams_t& operator=(const fogparams_t& src);
};
static_assert(sizeof(fogparams_t) == 0x60, "fogparams_t size");

fogparams_t& fogparams_t::operator=(const fogparams_t& src) = default;
