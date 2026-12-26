#pragma once
// src: RTTI (.?AVCNavShortestPathCost@@, .?AVCNavArea@@ in server.dll);
//      reads frozen work/include/source2/navlib_volumes.h read-only.
// Wave 30 standalone header (placed in work/src/server.dll/include/ per #2200).

#include <stddef.h>
#include <stdint.h>

#include "source2/navlib_volumes.h"

class CNavAreaCenterView : public CNavArea {
public:
    Vector GetCenter() const { return m_center; }
};
static_assert(sizeof(CNavAreaCenterView) == sizeof(CNavArea), "CNavAreaCenterView size");

class CNavShortestPathCostOps {
public:
    float ComputeCost(void* pUnused, const CNavAreaCenterView* pArea, const CNavAreaCenterView* pFromArea) const; // server.dll:0x9de620 (37 B, exact-refs)
};
