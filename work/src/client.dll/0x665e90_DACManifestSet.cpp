// src: client.dll:0x665e90 (constructor) and client.dll:0x665ee0 (destructor), the array constructor / destructor pair of
//      CDACClientSimulation::m_DefinitionManifests (client.dll:0x667c40)
#include "source2/dac_client_simulation.h"

DACManifestSet_t::DACManifestSet_t()
    : m_pPrecacheConfiguration(nullptr)
    , m_nStartedManifests(0)
    , m_bDeferrable(false) {
}

DACManifestSet_t::~DACManifestSet_t() {
}
