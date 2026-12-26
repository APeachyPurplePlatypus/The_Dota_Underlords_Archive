#pragma once
// src: RTTI (.?AVCNavShortestPathCost@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x9de5b0, 0x9de7a0);
//      reads navlib_volumes.h read-only.
// Standalone Source 2 server CNavShortestPathCost engine header.

#include <stddef.h>
#include <stdint.h>

#include "navlib_volumes.h"

struct NavCostResult {
    float m_flCost;    // +0x00
    Vector m_vecPoint; // +0x04
};
static_assert(offsetof(NavCostResult, m_vecPoint) == 0x04, "NavCostResult::m_vecPoint");
static_assert(sizeof(NavCostResult) == 0x10, "NavCostResult size");

float Server_NavAreaComputeDeltaZ(CNavArea* pArea, CNavArea* pFromArea); // src: server.dll:0xbb4140

// ---- CNavShortestPathCost (server.dll engine navigation path cost functor) ----
class CNavShortestPathCost {
public:
    virtual void Pc0(); virtual void Pc1(); virtual void Pc2(); virtual void Pc3();
    virtual void Pc4(); virtual void Pc5();
    // src: guess - slot 6, server.dll:0x9de7e0
    virtual void ComputeCenterCost(NavCostResult* pOut, CNavArea* pFromArea, CNavArea* pArea, const Vector* pPos);
    virtual float ComputeAreaCostImpl(CNavArea* pFromArea, CNavArea* pArea, float flDist, float flDeltaZ); // slot 7 (+0x38)
    virtual float ComputeLadderCostImpl(const Vector* pPos, CNavLadder* pLadder, CNavArea* pArea);         // slot 8 (+0x40)

    // src: guess - center cost dispatch at server.dll:0x9de7e0
    virtual float ComputeCenterCostImpl(const Vector* pPos, CNavArea* pArea, CNavArea* pFromArea); // slot 9 (+0x48)

    bool IsTraversable(CNavArea* pFromArea, CNavArea* pArea);                                                // server.dll:0x9de5b0 (86 B)
    void ComputeLadderCost(NavCostResult* pOut, CNavArea* pArea, CNavLadder* pLadder, const Vector* pPos);   // server.dll:0x9de7a0 (56 B)
};
