#include "source2/panorama_panels_tier1_p24.h"
#include "source2/panorama/panel_factory_registry.h"

namespace panorama {

// src: guess - client.dll:0xaf4470 passes the UI engine after subsystem startup.
void FinalizePanoramaGlobalTarget(void* target) {
    PanelFactoryMap& factories = PanelFactories();
    FOR_EACH_MAP_FAST(factories, index) {
        const PanelFactoryRegistration& registration = factories[index];
        const CPanoramaSymbol panelType(factories.Key(index).String());
        *registration.panelType = panelType;
        static_cast<IUIEngine*>(target)->RegisterPanelFactoryWithEngine(*registration.panelType, registration.factory);
    }
}

} // namespace panorama
