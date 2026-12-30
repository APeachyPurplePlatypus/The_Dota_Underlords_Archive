#pragma once

#include "source2/panorama/iuiengine.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlsymbol.h"

namespace panorama {

struct PanelFactoryRegistration {
    CPanel2DFactory* factory;
    CPanoramaSymbol* panelType;
};

using PanelFactoryMap = CUtlMap<CUtlSymbol, PanelFactoryRegistration, int, CDefLess<CUtlSymbol>>;

// src: guess - client.dll:0xb13bc0 and 0xb14230 share the local static at 0x104ba98.
inline PanelFactoryMap& PanelFactories() {
    static PanelFactoryMap factories;
    return factories;
}

} // namespace panorama
