#pragma once
// src: RTTI (.?AVCNavPathCostCore@@ in server.dll);
//      disasm server.dll:0x9dea60 (43 B, ??_G, sizeof == 0x30, Track B legacy src=None rebind);
//      reads frozen source2/tier0_memalloc.h read-only.
// Canonical Source 2 CNavPathCostCore header (server.dll).

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/tier0_memalloc.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

class CNavArea;
class CNavLadder;
class Vector;
struct NavCostResult;

// src: server.dll:0xbc8b43..0xbc8dc7 (24 B nav adjacency entry built for path cost queries)
struct NavConnection_t {
    CNavArea* m_pArea;       // +0x00
    CNavLadder* m_pLadder;   // +0x08
    int32_t m_nDirection;    // +0x10
    int8_t m_nDestEdge;      // +0x14
    bool m_bBlocked;         // +0x15
    uint16_t m_nFlags16;     // +0x16
};
static_assert(offsetof(NavConnection_t, m_bBlocked) == 0x15, "NavConnection_t::m_bBlocked");
static_assert(sizeof(NavConnection_t) == 0x18, "NavConnection_t size");

bool NavArea_IsConnected(const CNavArea* pArea, const CNavArea* pOther, bool bCheckLadders, int nFlags, const void* pExtra); // src: server.dll:0xbba970

class CPathCostBase {
public:
    virtual bool CanTraverse(const CNavArea* pArea, const CNavArea* pFromArea, const NavConnection_t* pConnection); // slot 0 (+0x00)
    virtual ~CPathCostBase() {} // slot 1 (+0x08), src: server.dll:0x9dea60 (??_7CPathCostBase@@6B@ @ 0xfac828)
    virtual bool IsTraversable(CNavArea* pFromArea, CNavArea* pArea);                                               // slot 2 (+0x10)
    virtual bool IsConnectionClear(const CNavArea* pFromArea, const NavConnection_t& connection);                   // slot 3 (+0x18)
    virtual void ComputeCost(NavCostResult* pOut, CNavArea* pArea, CNavArea* pFromArea, int nArg4, int nArg5, bool bArg6, void* pArg7); // slot 4 (+0x20)
    virtual void ComputeLadderCost(NavCostResult* pOut, CNavArea* pArea, CNavLadder* pLadder, const Vector* pPos);  // slot 5 (+0x28)
    virtual void ComputeCenterCost(NavCostResult* pOut, CNavArea* pFromArea, CNavArea* pArea, const Vector* pPos);  // slot 6 (+0x30)
    virtual float ComputeAreaCostImpl(CNavArea* pFromArea, CNavArea* pArea, float flDist, float flDeltaZ);          // slot 7 (+0x38)
    virtual float ComputeLadderCostImpl(const Vector* pPos, CNavLadder* pLadder, CNavArea* pArea);                  // slot 8 (+0x40)
    virtual float ComputeCenterCostImpl(const Vector* pPos, CNavArea* pArea, CNavArea* pFromArea);                  // slot 9 (+0x48)
    virtual bool IsAreaBlocked(const CNavArea* pArea);                                                              // slot 10 (+0x50)

    uint32_t m_nHullMask;           // +0x08 (tested against CNavArea::m_nHullIndex in 0x9de930)
    uint32_t m_nFlags0C;            // +0x0c
    uint64_t m_nAvoidAttributes;    // +0x10 (tested against CNavArea::m_nAttributeFlags in 0x9de9d0)
    bool m_bUseLadders;             // +0x18 (checked in 0x9de910)
    bool m_bRequireBidirectional;   // +0x19 (checked in 0x9de9d0)
    uint16_t m_nFlags1A;            // +0x1a
    float m_flStepHeight;           // +0x1c
    float m_flAvoidCostScale;       // +0x20
    float m_flMaxDropHeight;        // +0x24
    float m_flMaxJumpHeight;        // +0x28
    uint32_t m_nPathFlags;          // +0x2c
};
static_assert(offsetof(CPathCostBase, m_nAvoidAttributes) == 0x10, "CPathCostBase::m_nAvoidAttributes");
static_assert(offsetof(CPathCostBase, m_bRequireBidirectional) == 0x19, "CPathCostBase::m_bRequireBidirectional");
static_assert(sizeof(CPathCostBase) == 0x30, "CPathCostBase size");

class CNavPathCostCore : public CPathCostBase {
public:
    CNavPathCostCore();
    bool CanTraverse(const CNavArea* pArea, const CNavArea* pFromArea, const NavConnection_t* pConnection) override; // src: server.dll:0x9de9d0 (138 B)
};
static_assert(sizeof(CNavPathCostCore) == 0x30, "CNavPathCostCore size");
