#pragma once
// src: RTTI .?AVCDebugVisualizerAbsTime@@ (vtable server.dll:0xc69e70, client.dll:0xcaaab8); str
//      "C:\buildworker\dac_rel_win64\build\src\bonesetup\clabelleddebughelper.cpp" (server.dll:0xb00790);
//      server.dll:0xafff20..0xb01aad / client.dll:0xa34ec0..0xa36a4d
// guess: method names. client.dll/0xa34420_CLabelledDebugHelper.cpp has an older private description of the class.

#include "color.h"
#include "debug_visualizer.h"
#include "mathlib/transform_simd.h"
#include "tier1/convar.h"
#include "tier1/utlstring.h"

extern IDebugOverlaySystem* g_pDebugOverlaySystem; // src: server.dll:0x1254468, client.dll:0x111bd68

class IDebugOverlayContext; // guess: name; the object behind +0x08

class CDebugVisualizerAbsTime : public IDebugVisualizer {
public:
    CDebugVisualizerAbsTime() : m_pOverlayContext(static_cast<IDebugOverlayContext*>(g_pDebugOverlaySystem->CreateDebugContext(1))) {}
    ~CDebugVisualizerAbsTime() override; // slot 0, src: server.dll:0xaff420

    void OnUpdate(float flTime, bool bPaused) override;                                             // slot 1, src: server.dll:0xb01380
    void OnSetActiveOverlays(const void* pUnused, const void* pContext, float flDuration) override; // slot 2, src: server.dll:0xb00770
    void SetTimeRange(float flStart, float flEnd) override;                                         // slot 3, src: server.dll:0xaff520

    void AddLine(float flDuration, const VectorAligned& vecStart, const VectorAligned& vecEnd, const Color& color, const char* pszFormat, ...); // src: server.dll:0xafff20
    void AddLineWithWidth(float flDuration, const VectorAligned& vecStart, const VectorAligned& vecEnd, const Color& color, float flWidth,
                          const char* pszFormat, ...); // src: server.dll:0xaffcb0
    void AddAxis(const CTransform& transform, float flSize, const char* pszFormat, ...); // src: server.dll:0xafffd0
    void AddAxis(const VectorAligned& vecOrigin, const QuaternionAligned& qRotation, float flSize, const char* pszFormat, ...); // src: server.dll:0xb00090
    void AddAxis(float flDuration, const VectorAligned& vecOrigin, const QuaternionAligned& qRotation, float flSize,
                 const char* pszFormat, ...); // src: server.dll:0xb00130
    void AddText(const VectorAligned& vecPosition, const Color& color, const char* pszFormat, ...); // src: server.dll:0xb016e0
    void AddText(float flDuration, const VectorAligned& vecPosition, const Color& color, const char* pszFormat, ...); // src: server.dll:0xb01780
    void AddTextLine(float flDuration, const VectorAligned& vecPosition, int nLine, const Color& color, const char* pszFormat, ...); // src: server.dll:0xb01830

private:
    IDebugOverlayContext* m_pOverlayContext; // +0x08
};
static_assert(sizeof(CDebugVisualizerAbsTime) == 0x10, "CDebugVisualizerAbsTime size");

// src: RTTI .?AVIAnimationDebugRenderer@@, .?AVCLabelledDebugHelper@@ (vtables server.dll:0xc69ee0, 0xc69f08 at +0x10).
// guess: method names and parameter types; slot order from the server vtable
class IAnimationDebugRenderer {
public:
    virtual ~IAnimationDebugRenderer() {}
    virtual void DrawBox(const VectorAligned& vecMins, const VectorAligned& vecMaxs, const Color& color, const CUtlString& strLabel) = 0;
    virtual void DrawSphere(const VectorAligned& vecCenter, float flRadius, const Color& color, const CUtlString& strLabel) = 0;
    virtual void DrawText(const CTransform& transform, float flSize, const CUtlString& strLabel) = 0;
    virtual void DrawLine(const VectorAligned& vecStart, const VectorAligned& vecEnd, const Color& color, const CUtlString& strLabel) = 0;
    virtual void DrawArc() = 0;        // server.dll:0xb01190
    virtual void PushDebugScope() = 0; // server.dll:0xb01260
    virtual void PopDebugScope() = 0;  // server.dll:0xb01200
};

class CLabelledDebugHelper : public CDebugVisualizerAbsTime, public IAnimationDebugRenderer {
public:
    CLabelledDebugHelper() {}
    ~CLabelledDebugHelper() override; // src: server.dll:0xaff480

    void DrawBox(const VectorAligned& vecMins, const VectorAligned& vecMaxs, const Color& color, const CUtlString& strLabel) override;
    void DrawSphere(const VectorAligned& vecCenter, float flRadius, const Color& color, const CUtlString& strLabel) override;
    void DrawText(const CTransform& transform, float flSize, const CUtlString& strLabel) override;
    void DrawLine(const VectorAligned& vecStart, const VectorAligned& vecEnd, const Color& color, const CUtlString& strLabel) override;
    void DrawArc() override;
    void PushDebugScope() override;
    void PopDebugScope() override;
};
static_assert(sizeof(CLabelledDebugHelper) == 0x18, "CLabelledDebugHelper size");
