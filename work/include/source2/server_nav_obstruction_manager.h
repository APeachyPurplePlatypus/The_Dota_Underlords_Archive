#pragma once
// src: RTTI (.?AVCNavObstructionManager@@ in server.dll, COL off=0x0);
//      disasm server.dll:0xa1b4f0 (184 B).
// Standalone Source 2 server CNavObstructionManager header.

#include <stddef.h>
#include <stdint.h>

struct CNavObstructionGlobalVars {
    float m_flRealTime;              // +0x00
    int32_t m_nFrameCount;           // +0x04
    float m_flAbsFrameTime;          // +0x08
    float m_flAbsFrameStartTimeStdDev; // +0x0c
    float m_flCurTime;               // +0x10
    float m_flFrameTime;             // +0x14
    int32_t m_nMaxClients;           // +0x18
    int32_t m_nTickCount;            // +0x1c
    float m_flIntervalPerTick;       // +0x20
    float m_flSimTime;               // +0x24
    void (*m_pfnSyncTime)(bool);     // +0x28
    bool m_bInSimulation;            // +0x30
    bool m_bEnableAssertions;        // +0x31
};
static_assert(offsetof(CNavObstructionGlobalVars, m_flCurTime) == 0x10, "m_flCurTime");
static_assert(offsetof(CNavObstructionGlobalVars, m_pfnSyncTime) == 0x28, "m_pfnSyncTime");
static_assert(offsetof(CNavObstructionGlobalVars, m_bInSimulation) == 0x30, "m_bInSimulation");
static_assert(offsetof(CNavObstructionGlobalVars, m_bEnableAssertions) == 0x31, "m_bEnableAssertions");

class INavObstructionNetworkChainer {
public:
    virtual void Slot0();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, uint16_t nPathIndex); // +0x08
};

struct CNavObstructionTimerState {
    void* m_pOwner00;                                 // +0x00
    void* m_pData08;                                  // +0x08
    uint32_t m_nCapacity10;                           // +0x10
    uint32_t m_nReserved14;                           // +0x14
    uint32_t m_nCount18;                              // +0x18
    uint32_t m_nReserved1C;                           // +0x1c
    void* m_pExtra20;                                 // +0x20
    INavObstructionNetworkChainer* m_pChainerVTable;  // +0x28 (embedded subobject vtable)
    float m_flDuration;                               // +0x30
    float m_flTimestamp;                              // +0x34
};
static_assert(offsetof(CNavObstructionTimerState, m_pChainerVTable) == 0x28, "m_pChainerVTable");
static_assert(offsetof(CNavObstructionTimerState, m_flDuration) == 0x30, "m_flDuration");
static_assert(offsetof(CNavObstructionTimerState, m_flTimestamp) == 0x34, "m_flTimestamp");

class CNavObstructionTimerSubobj {
public:
    virtual void Slot0();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, uint16_t nPathIndex); // +0x08

    float m_flDuration;  // +0x08 (+0x30 in outer)
    float m_flTimestamp; // +0x0c (+0x34 in outer)
};
static_assert(offsetof(CNavObstructionTimerSubobj, m_flDuration) == 0x08, "m_flDuration");
static_assert(offsetof(CNavObstructionTimerSubobj, m_flTimestamp) == 0x0c, "m_flTimestamp");

struct CNavObstructionState {
    void* m_pOwner00;                    // +0x00
    void* m_pData08;                     // +0x08
    uint32_t m_nCapacity10;              // +0x10
    uint32_t m_nReserved14;              // +0x14
    uint32_t m_nCount18;                 // +0x18
    uint32_t m_nReserved1C;              // +0x1c
    void* m_pExtra20;                    // +0x20
    CNavObstructionTimerSubobj m_Timer;  // +0x28
};
static_assert(offsetof(CNavObstructionState, m_Timer) == 0x28, "m_Timer");

extern CNavObstructionGlobalVars* g_pNavObstructionGlobals; // src: server.dll:0x125e630

class INavObstacle;
struct NavObstructionQueue;

// ---- CNavObstructionManager (server.dll:0xa1b4f0) ----
class CNavObstructionManager {
public:
    CNavObstructionManager(); // src: server.dll 0xa19f90
    ~CNavObstructionManager();
    static CNavObstructionManager& Instance() {
        static CNavObstructionManager manager;
        return manager;
    }
    void UnregisterObstacle(INavObstacle* pObstacle); // src: guess - server.dll:0xa1b850, called on removal
    void MarkDirtyTimer(); // server.dll:0xa1b4f0 (184 B)

    void* m_pOwner00;                // +0x00
    void* m_pBlockMgr;               // +0x08
    CNavObstructionState* m_pState;  // +0x10
    NavObstructionQueue* m_pQueue;                // +0x18
    void* m_pActiveList;             // +0x20
    void* m_pTileData;               // +0x28
    void* m_pSpatialHash;            // +0x30
};
static_assert(offsetof(CNavObstructionManager, m_pState) == 0x10, "CNavObstructionManager::m_pState");
static_assert(sizeof(CNavObstructionManager) == 0x38, "CNavObstructionManager size");
