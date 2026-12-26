// The helper singletons of the body components (Instance). server.dll:0xa4de0, 0x6f9e90, 0x700050, 0x7034a0;
// client.dll:0x24afe0, 0x5f2b80, 0x5fb260, 0x5fe290 (with /DCLIENT_DLL)
// src: RTTI and class info names, see body_component_helper.h
#include "source2/body_component_helper.h"

template ReferencedComponentHelper<CBodyComponent>* ReferencedComponentHelper<CBodyComponent>::Instance();
template ReferencedComponentHelper<CBodyComponentBaseAnimating>* ReferencedComponentHelper<CBodyComponentBaseAnimating>::Instance();
template ReferencedComponentHelper<CBodyComponentBaseAnimatingOverlay>* ReferencedComponentHelper<CBodyComponentBaseAnimatingOverlay>::Instance();
template ReferencedComponentHelper<CBodyComponentBaseModelEntity>* ReferencedComponentHelper<CBodyComponentBaseModelEntity>::Instance();
