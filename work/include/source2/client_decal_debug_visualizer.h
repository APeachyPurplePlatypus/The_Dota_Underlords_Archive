#pragma once
// src: RTTI (.?AVCDecalGameSystemDebugVisualizer@@, .?AVIDebugVisualizer@@ in client.dll:0x843e50)
// Canonical Source 2 CDecalGameSystemDebugVisualizer header (reads debug_visualizer.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "debug_visualizer.h"

extern IDebugOverlaySystem* g_pDecalDebugOverlaySystem; // src: client.dll:0x111bd68

// The object behind IEngineServiceMgr::GetDebugVisualizerMgr; read at client.dll:0x842756, 0x8427f9. guess: member names
class IDebugVisualizerMgr {
public:
    virtual void v00() = 0;
    virtual void AddVisualizer(uint32_t nId, IDebugVisualizer* pVisualizer, int nUnknown) = 0; // slot 1 (+0x08)
    virtual IDebugVisualizer* RemoveVisualizer(uint32_t nId) = 0;                              // slot 2 (+0x10)
};

// A string token hash; the text is not in the module.
const uint32_t DECAL_DEBUG_VISUALIZER_ID = 0x63a450e3; // src: client.dll:0x84274b guess: name

class CDecalGameSystemDebugVisualizer : public IDebugVisualizer {
public:
    void* m_pOwner;        // +0x08
    void* m_pDebugContext; // +0x10

    // expanded at client.dll:0x842789
    CDecalGameSystemDebugVisualizer(void* pOwner) {
        m_pOwner = pOwner;
        m_pDebugContext = g_pDecalDebugOverlaySystem->CreateDebugContext(0);
    }
    ~CDecalGameSystemDebugVisualizer() override; // src: client.dll:0x843e50
    void OnUpdate(float flTime, bool bPaused) override;
    void OnSetActiveOverlays(const void* pUnused, const void* pContext, float flDuration) override;
    void SetTimeRange(float flStart, float flEnd) override;
};
static_assert(offsetof(CDecalGameSystemDebugVisualizer, m_pDebugContext) == 0x10, "m_pDebugContext");
static_assert(sizeof(CDecalGameSystemDebugVisualizer) == 0x18, "CDecalGameSystemDebugVisualizer size");
