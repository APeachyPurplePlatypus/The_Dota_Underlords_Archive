#pragma once
// src: RTTI .?AVCPathCostRecorder@@ : .?AVCPathCostBase@@ : .?AVIPathCost@@ (vtable server.dll:0xfac668, 7 slots;
//      built on the stack by server.dll:0xa30730). Method, parameter and member names are guesses: the class wraps
//      another path cost, forwards every question to it and keeps the areas it rejected and the costs it returned.
// CPathCostBase in nav_path_cost_core_g14.h is an older view (destructor first); it is not used here.

#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib/vector.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1_containers.h"

class CBaseEntity;
class CNavArea;
class CNavLadder;

class __declspec(novtable) IPathCost { // no vtable of its own in the shipped module: server.dll:0x9de580 ends with CPathCostBase's
public:
    virtual bool IsAreaTraversable(CNavArea* pFromArea, CNavArea* pArea) = 0; // slot 0
    virtual ~IPathCost() {}                                                   // slot 1
    virtual bool PcSlot2() = 0;
    virtual bool PcSlot3() = 0;
    virtual void ComputeAreaCost(float* pCostOut, CNavArea* pArea, CNavArea* pFromArea, int nArg4, int nArg5, bool bArg6, void* pArg7) = 0; // slot 4
    virtual void PcSlot5(float* pCostOut) = 0;
    virtual void PcSlot6(float* pCostOut) = 0;
};

struct PathCostRecord_t {
    CNavArea* m_pArea;     // +0x00
    CNavArea* m_pFromArea; // +0x08
    float m_flCost;        // +0x10 (-1 = not traversable)
};
static_assert(sizeof(PathCostRecord_t) == 0x18, "PathCostRecord_t size");

class CPathCostRecorder : public IPathCost {
public:
    bool IsAreaTraversable(CNavArea* pFromArea, CNavArea* pArea) override; // server.dll:0xa2df30 (136 B)
    ~CPathCostRecorder() override;                                         // server.dll:0x9eca50
    bool PcSlot2() override;                                               // server.dll:0x9eca10
    bool PcSlot3() override;                                               // server.dll:0x9eca30
    void ComputeAreaCost(float* pCostOut, CNavArea* pArea, CNavArea* pFromArea, int nArg4, int nArg5, bool bArg6, void* pArg7) override; // server.dll:0xa2dfc0 (169 B)
    void PcSlot5(float* pCostOut) override;                                // server.dll:0xa2e070
    void PcSlot6(float* pCostOut) override;                                // server.dll:0xa2e090

    // src: disasm server.dll:0xa2dab0 (446 B; sole caller server.dll:0xa30730 @ 0xa308a2).
    // src: guess - method name StartRecording and fields +0x18..+0x4c inferred from initialization sequence.
    void StartRecording(IPathCost* pPathCost, CBaseEntity* pEntity, CNavArea* pStartArea, const Vector& vecStart, CNavArea* pGoalArea, const Vector& vecGoal);

    void* m_pReserved08;                             // +0x08
    IPathCost* m_pPathCost;                          // +0x10 the wrapped cost
    CBaseHandle m_hEntity;                           // +0x18
    CNavArea* m_pStartArea;                          // +0x20
    Vector m_vecStart;                               // +0x28
    CNavArea* m_pGoalArea;                           // +0x38
    Vector m_vecGoal;                                // +0x40
    CUtlVector<PathCostRecord_t> m_vecRejectedAreas; // +0x50
    CUtlVector<PathCostRecord_t> m_vecAreaCosts;     // +0x68
    CUtlVector<CNavArea*> m_vecDebugAreas;           // +0x80, src: guess - collected recorded areas (server.dll:0xa2dc70)
};
static_assert(offsetof(CPathCostRecorder, m_pPathCost) == 0x10, "CPathCostRecorder::m_pPathCost");
static_assert(offsetof(CPathCostRecorder, m_vecRejectedAreas) == 0x50, "CPathCostRecorder::m_vecRejectedAreas");
static_assert(offsetof(CPathCostRecorder, m_vecAreaCosts) == 0x68, "CPathCostRecorder::m_vecAreaCosts");
static_assert(offsetof(CPathCostRecorder, m_vecDebugAreas) == 0x80, "CPathCostRecorder::m_vecDebugAreas");

extern CPathCostRecorder* g_pPathCostRecorder; // server.dll:0x12bdf98
void CollectRecordedAreas();                   // server.dll:0xa2dc70 (692 B)
