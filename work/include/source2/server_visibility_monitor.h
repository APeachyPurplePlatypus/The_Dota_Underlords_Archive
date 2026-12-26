#pragma once
// src: RTTI (.?AVCVisibilityMonitor@@ in server.dll, COL off=0x0);
//      reads server_entities.h and gameeventmanager.h read-only.
// Standalone Source 2 server CVisibilityMonitor header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "server_entities.h"
#include "gameeventmanager.h"

extern ConVar* g_pVisMonitorIntervalConVar; // src: server.dll:0x1281868

class IVisibilityMonitorGameSystem {
public:
    virtual ~IVisibilityMonitorGameSystem();

    void* m_pSystemName; // +0x08
    void* m_pSystemCtx;  // +0x10
};
static_assert(sizeof(IVisibilityMonitorGameSystem) == 0x18, "IVisibilityMonitorGameSystem size");

// ---- CVisibilityMonitor (server.dll:0x813150, sizeof 0x48) ----
class CVisibilityMonitor : public IVisibilityMonitorGameSystem {
public:
    ~CVisibilityMonitor() override;
    void Reset(); // server.dll:0x813150 (98 B)

    CUtlVectorMemAlloc<void*> m_vecEntries; // +0x18..+0x30
    int32_t m_nCurrentIndex;                // +0x30
    float m_flNextUpdateTime;               // +0x34
    Vector m_vecLastEyePos;                 // +0x38..+0x44
    int32_t m_nMonitorTailPad;              // +0x44
};
static_assert(offsetof(CVisibilityMonitor, m_vecEntries) == 0x18, "CVisibilityMonitor::m_vecEntries");
static_assert(offsetof(CVisibilityMonitor, m_flNextUpdateTime) == 0x34, "CVisibilityMonitor::m_flNextUpdateTime");
static_assert(offsetof(CVisibilityMonitor, m_vecLastEyePos) == 0x38, "CVisibilityMonitor::m_vecLastEyePos");
static_assert(sizeof(CVisibilityMonitor) == 0x48, "CVisibilityMonitor size");
