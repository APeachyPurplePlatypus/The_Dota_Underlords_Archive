// src: RTTI .?AVCNavPathCostCore@@ slot 3 (server.dll:0x9de840, 196 B)
#include "source2/navlib_volumes.h"

struct NavConnection_t { // guess: name; only the first member is read here
    CNavArea* m_pArea;
};

// guess: method names
class CNavPathCostCore {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual bool IsConnectionClear(const CNavArea* pFromArea, const NavConnection_t& connection); // slot 3
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual bool IsAreaBlocked(const CNavArea* pArea); // slot 10 (+0x50)
};

// The area has the flag of an obstacle or its obstacle is higher than a step. guess: meaning of the flag and of +0xad
static inline bool HasObstacle(const CNavArea* pArea) {
    uint8_t nObstacleHeight = pArea->m_avoidanceObstacleHeight;
    return (pArea->m_nAttributeFlags & 0x80) || nObstacleHeight > g_flNavStepHeight;
}

// server.dll:0x9de840
bool CNavPathCostCore::IsConnectionClear(const CNavArea* pFromArea, const NavConnection_t& connection) {
    const CNavArea* pToArea = connection.m_pArea;
    bool bToObstacle = HasObstacle(pToArea);
    bool bFromObstacle = HasObstacle(pFromArea);
    bool bToBlocked = IsAreaBlocked(pToArea);
    bool bFromBlocked = IsAreaBlocked(pFromArea);
    if (bToBlocked || bFromBlocked || bToObstacle || bFromObstacle)
        return false;
    return true;
}
