// Helper singletons for CBodyComponentSkeletonInstance and CBodyComponentPoint:
// server.dll:0xa5060, 0xa52e0; client.dll:0x24b260, 0x24b4e0.
// src: RTTI .?AV?$CEntityComponentHelperT@VCBodyComponentSkeletonInstance@@... and CBodyComponentPoint;
//      companion to work/src/tus/body_component_helpers.cpp (body_component_helper.h).
#include "source2/body_component_helper.h"

extern template ReferencedComponentHelper<CBodyComponent>* ReferencedComponentHelper<CBodyComponent>::Instance();
template ReferencedComponentHelper<CBodyComponentSkeletonInstance>* ReferencedComponentHelper<CBodyComponentSkeletonInstance>::Instance();
template ReferencedComponentHelper<CBodyComponentPoint>* ReferencedComponentHelper<CBodyComponentPoint>::Instance();
