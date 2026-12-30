#pragma once
// CDebugOverlayGameSystem: the game system that owns the debug overlays (the two shared ones and a pair for each spawn
// group) and forwards the visualizer notifications to them.
// src: RTTI .?AVCDebugOverlayGameSystem@@ (bases CAutoGameSystem, IDebugVisualizer +0x10; vtables client.dll:0xe531d0,
//      0xe53180); str "debugoverlay"; methods client.dll:0x6d9220..0x6d9f30
// guess: every member and overlay slot name.
#include <stddef.h>
#include <stdint.h>

#include "debug_overlay_spawn_group.h"
#include "debug_visualizer.h"
#include "entity_common.h"
#include "tier1/utlhashtable.h"

class Vector;
class Quaternion;
struct matrix3x4_t;

class IDebugOverlay {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Update(float flTime); // slot 4 (+0x20)
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void AddBoxOverlay(const Vector& vecOrigin, const Vector& vecMins, const Vector& vecMaxs, const Quaternion& qOrientation,
                               const ColorRGBA_t& color, bool bNoDepthTest, double flDuration); // slot 15 (+0x78) client.dll:0x2b1f41
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27();
    virtual void AddCoordFrameOverlay(const matrix3x4_t& frame, float flScale, bool bNoDepthTest, double flDuration); // slot 28 (+0xe0) client.dll:0x2b214e
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40();
    virtual void AddTextOverlayMessage(const char* pszMsg, double flTime, const ColorRGBA_t& color); // slot 41 (+0x148)
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72();
    virtual void ClearScope(int32_t nScope);                                    // slot 73 (+0x248)
    virtual void PopScope();                                                    // slot 74 (+0x250)
    virtual void PushScope(int32_t nScope);                                     // slot 75 (+0x258)
    virtual void v76();
    virtual void PushTimedOverlay(const void* pContext, float flDuration);      // slot 77 (+0x268)
    virtual void SetTimeRange(float flEnd, float flStart);                      // slot 78 (+0x270)
};

extern IDebugOverlay* g_pDebugOverlay;           // src: client.dll:0x1142088 the overlay new items go to
extern IDebugOverlay* g_pPausedDebugOverlay;     // src: client.dll:0x1142098
extern IDebugOverlay* g_pCurrentDebugOverlay;    // src: client.dll:0x118d6a8, server.dll:0x12b36a0
extern IDebugOverlay* g_pParticleDebugOverlay;   // src: client.dll:0x118e7d0

class CDebugOverlayGameSystem : public CAutoGameSystem, public IDebugVisualizer, public IConsoleDisplayFunc {
public:
    CDebugOverlayGameSystem()
        : m_pChannelA(nullptr), m_pChannelB(nullptr), m_pFrameTimer(nullptr), m_bOverlayEnabled(true), m_bOverlayPaused(false) {}

    void GameDeactivate(const EventGameDeactivate_t& msg) override;                                 // client.dll:0x6d9830
    void SetGameSystemGlobal(IGameSystem* pSystem) override;                                        // client.dll:0x6d9200
    void OnUpdate(float flTime, bool bPaused) override;                                             // client.dll:0x6d9da0
    void OnSetActiveOverlays(const void* pUnused, const void* pContext, float flDuration) override; // client.dll:0x6d9ed0
    void SetTimeRange(float flStart, float flEnd) override;                                         // client.dll:0x6d9f30
    void ColorPrint(const ColorRGBA_t& clr, const char* pMessage) override;                         // client.dll:0x6d9510
    void AddWhiteDeveloperMessage(const char* pszMsg) override;                                     // client.dll:0x6d95b0
    void AddGoldDeveloperMessage(const char* pszMsg) override;                                      // client.dll:0x6d9620
    void v03() override;

    IDebugOverlay* GetActiveOverlay(const SpawnGroupDebugOverlays_t& overlays) const {
        return m_bOverlayPaused ? overlays.m_pPausedOverlay : overlays.m_pOverlay;
    }

    void* m_pUnused20;                       // +0x20 guess: name and type. No code reads or writes these 8 bytes (the constructor, inlined at
                                             // client.dll:0x71d8f0, skips them)
    CUtlHashtable<uint32_t, SpawnGroupDebugOverlays_t> m_SpawnGroupOverlays; // +0x28
    IDebugOverlay* m_pChannelA;              // +0x48
    IDebugOverlay* m_pChannelB;              // +0x50 the overlay used while paused
    void* m_pFrameTimer;                     // +0x58 guess: name; the "debugoverlay" render pass handle 0x6d9690 creates
    bool m_bOverlayEnabled;                  // +0x60
    bool m_bOverlayPaused;                   // +0x61
};
static_assert(offsetof(CDebugOverlayGameSystem, m_SpawnGroupOverlays) == 0x28, "m_SpawnGroupOverlays offset");
static_assert(offsetof(CDebugOverlayGameSystem, m_pChannelA) == 0x48, "m_pChannelA offset");
static_assert(offsetof(CDebugOverlayGameSystem, m_bOverlayEnabled) == 0x60, "m_bOverlayEnabled offset");
static_assert(sizeof(CDebugOverlayGameSystem) == 0x68, "CDebugOverlayGameSystem size");

extern CDebugOverlayGameSystem* g_pDebugOverlayGameSystem; // src: client.dll:0x1142090
