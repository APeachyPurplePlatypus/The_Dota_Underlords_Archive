// src: RTTI (.?AVCDebugOverlayGameSystem@@, vtable client.dll:0xe531d0 slot 8),
//      str ("debugoverlay" @ client.dll:0xe49440);
//      client.dll:0x6d9690 (409 B) — CDebugOverlayGameSystem::GameActivate.
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/debug_overlay_game_system_client.h"
#include "source2/vscript_concmd_g13.h"

struct ColorRGBA_t {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
    ColorRGBA_t(uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca) : r(cr), g(cg), b(cb), a(ca) {}
};

class IDebugOverlay {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void SetTickInterval(float flInterval);     // slot 7 (+0x38)
    virtual void v08();
    virtual void SetDefaultColor(const ColorRGBA_t& c); // slot 9 (+0x48)
    virtual void v10();
    virtual void SetOverlayFlags(int nFlags);           // slot 11 (+0x58)
};

class IDebugOverlaySystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55();
    virtual IDebugOverlay* CreateDebugContext(int nType); // slot 56 (+0x1c0)
};

class IDebugVisualizerMgr {
public:
    virtual void v00();
    virtual void RegisterVisualizer(uint32_t nId, IDebugVisualizer* pVisualizer, void* pContext); // slot 1 (+0x08)
};

class IEngineServiceMgr {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual IDebugVisualizerMgr* GetDebugVisualizerMgr(); // slot 29 (+0xe8)
};

struct CGlobalVarsClient {
    float m_flRealTime;
    int32_t m_nFrameCount;
    float m_flAbsFrameTime;
    float m_flAbsFrameStartStdDev;
    float m_flCurTime;
    int32_t m_nMaxClients;
    int32_t m_nTickCount;
    float m_flIntervalPerTick; // +0x1c
};
static_assert(offsetof(CGlobalVarsClient, m_flIntervalPerTick) == 0x1c, "m_flIntervalPerTick offset");

extern IDebugOverlaySystem* g_pDebugOverlaySystem;     // src: client.dll:0x111bd68
extern CGlobalVarsClient* gpGlobals;                   // src: client.dll:0x105fa28
extern IEngineServiceMgr* g_pEngineServiceMgr;         // src: client.dll:0x111bed8
extern CDebugOverlayGameSystem* g_pDebugOverlayGameSystem; // src: client.dll:0x1142090
extern IDebugOverlay* g_pDebugOverlay;                 // src: client.dll:0x1142088
extern IDebugOverlay* g_pPausedDebugOverlay;           // src: client.dll:0x1142098
extern IDebugOverlay* g_pCurrentDebugOverlay;          // src: client.dll:0x118d6a8
extern IDebugOverlay* g_pParticleDebugOverlay;         // src: client.dll:0x118e7d0

extern void* GetDebugOverlayScriptDesc();              // src: guess - client.dll:0x6dc680

// client.dll:0x6d9690 (409 B)
void CDebugOverlayGameSystem::GameActivate(const EventGameActivate_t& msg) {
    (void)msg;
    IDebugOverlay* pChannelA = g_pDebugOverlaySystem->CreateDebugContext(1);
    CGlobalVarsClient* pGlobals = gpGlobals;
    m_pChannelA = pChannelA;
    pChannelA->SetTickInterval(pGlobals ? pGlobals->m_flIntervalPerTick : 0.015f);
    m_pChannelA->SetDefaultColor(ColorRGBA_t(255, 0, 0, 255));
    m_pChannelA->SetOverlayFlags(0);

    m_pChannelB = g_pDebugOverlaySystem->CreateDebugContext(1);
    m_pChannelB->SetDefaultColor(ColorRGBA_t(0, 0, 255, 255));
    m_pChannelB->SetOverlayFlags(2);

    g_pEngineServiceMgr->GetDebugVisualizerMgr()->RegisterVisualizer(
        0x5e13f7ec, static_cast<IDebugVisualizer*>(g_pDebugOverlayGameSystem), nullptr);

    IDebugOverlay* pOverlay = m_pChannelA;
    IVScriptVM* pVM = g_pVScriptVM;
    IDebugOverlay* pPaused = m_pChannelB;
    g_pPausedDebugOverlay = pPaused;
    g_pDebugOverlay = pOverlay;
    g_pCurrentDebugOverlay = pOverlay;
    g_pParticleDebugOverlay = pOverlay;

    if (pVM != nullptr) {
        void* hScript = pVM->RegisterInstance(GetDebugOverlayScriptDesc(), pOverlay);
        pVM->SetValue(nullptr, "debugoverlay", VScriptVariant_t(hScript));
        m_pFrameTimer = hScript;
    }
}
