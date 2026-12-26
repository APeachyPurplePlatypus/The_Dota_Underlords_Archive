#pragma once
// src: RTTI (.?AVIDebugVisualizer@@ @ client.dll:0xcaaa90, .?AVCDebugVisualizerAbsTime@@ @ 0xcaaab8,
//      .?AVCLabelledDebugHelper@@ @ 0xa34420, .?AVCDebugOverlayGameSystem@@ @ 0xe53180;
//      client.dll:0x86ee90 IDebugOverlaySystem slot 50 AddLine, 0xa34420 slot 57 ReleaseDebugContext)
// Canonical Source 2 debug visualizer & overlay interface header shared across
// 0x86de30_CParticleSystemQuery.cpp, 0x6d9450_CDebugOverlayGameSystem.cpp, and 0xa34420_CLabelledDebugHelper.cpp.

#include <stddef.h>
#include <stdint.h>

struct ColorRGBA_t {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    ColorRGBA_t() = default;
    ColorRGBA_t(uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca) : r(cr), g(cg), b(cb), a(ca) {}
};
static_assert(sizeof(ColorRGBA_t) == 4, "ColorRGBA_t size");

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
    virtual void AddLine(const void* pStart, const void* pEnd, float flRadius, void* pExtra, float flDuration, bool bNoDepth); // slot 50 (+0x190)
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    // slot 56 (+0x1c0), guess: name and parameter. src: server.dll:0xb00860
    virtual void* CreateDebugContext(int nType);
    virtual void ReleaseDebugContext(void* pContext); // slot 57 (+0x1c8)
};

// src: RTTI (.?AVIDebugVisualizer@@, client.dll:0xcaaa90, slot 0 = 0x6d91b0 dtor, slots 1..3 pure); the overriding slots of
//      CDebugOverlayGameSystem are client.dll:0x6d9da0, 0x6d9ed0, 0x6d9f30 (vtable 0xe531a8). guess: slot names.
class IDebugVisualizer {
public:
    virtual ~IDebugVisualizer() {}
    virtual void OnUpdate(float flTime, bool bPaused) = 0;                                               // slot 1 (+0x08)
    virtual void OnSetActiveOverlays(const void* pUnused, const void* pContext, float flDuration) = 0;   // slot 2 (+0x10)
    virtual void SetTimeRange(float flStart, float flEnd) = 0;                                           // slot 3 (+0x18)
};
static_assert(sizeof(IDebugVisualizer) == 0x08, "IDebugVisualizer size");

// src: RTTI .?AVIConsoleDisplayFunc@@ (second interface base of CDebugOverlayGameSystem, vtable client.dll:0xe53180); public
//      SDK icvar.h IConsoleDisplayFunc: ColorPrint, Print, DPrint. The last two keep the names of their recorded overrides.
class IConsoleDisplayFunc {
public:
    virtual void ColorPrint(const ColorRGBA_t& clr, const char* pMessage) = 0; // slot 0
    virtual void AddWhiteDeveloperMessage(const char* pszMsg) = 0;             // slot 1, SDK Print
    virtual void AddGoldDeveloperMessage(const char* pszMsg) = 0;              // slot 2, SDK DPrint
    virtual void v03() = 0;                                                    // slot 3, empty in CDebugOverlayGameSystem
};
