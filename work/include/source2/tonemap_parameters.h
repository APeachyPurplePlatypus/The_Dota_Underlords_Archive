#pragma once
// src: schema TonemapParameters_t (server.dll class binding 0x115faa0, sizeof 0x28, 8 fields); constructor
//      server.dll:0x3df3b0 (stores the vtable 0xe2b910 and reports every field through slot 0 with
//      (offset, -1, ChangeAccessorFieldPathIndex_t())), copy assignment 0x3ddf20; schema class ops 0x3dde60.
// Embedded networked tonemap settings (player local data / tonemap controller).

#include <stddef.h>
#include <stdint.h>

#include "networkvar.h" // a source that needs the server notifications defines GAME_DLL first
#include "server_fog.h"

struct TonemapParameters_t {
    typedef TonemapParameters_t ThisClass;
    TonemapParameters_t();                                       // server.dll:0x3df3b0
    TonemapParameters_t& operator=(const TonemapParameters_t&);  // server.dll:0x3ddf20
    // slot 0: called by the constructor for each field. guess: name (the entity-side notification is NetworkStateChanged)
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex);

    CNetworkVar(float, m_flAutoExposureMin);            // +0x08
    CNetworkVar(float, m_flAutoExposureMax);            // +0x0c
    CNetworkVar(float, m_flExposureCompensationScalar); // +0x10
    CNetworkVar(float, m_flTonemapPercentTarget);       // +0x14
    CNetworkVar(float, m_flTonemapPercentBrightPixels); // +0x18
    CNetworkVar(float, m_flTonemapMinAvgLum);           // +0x1c
    CNetworkVar(float, m_flRate);                       // +0x20
    CNetworkVar(float, m_flAccelerateExposureDown);     // +0x24
};
static_assert(offsetof(TonemapParameters_t, m_flAutoExposureMin) == 0x08, "TonemapParameters_t::m_flAutoExposureMin");
static_assert(sizeof(TonemapParameters_t) == 0x28, "TonemapParameters_t size");
