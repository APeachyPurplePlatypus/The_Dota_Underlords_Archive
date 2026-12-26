// src: RTTI (.?AVCLabelledDebugHelper@@, .?AVCDebugVisualizerAbsTime@@, .?AVIDebugVisualizer@@,
//      .?AVIAnimationDebugRenderer@@ in client.dll & server.dll;
//      str "%s" @ client.dll:0xd08248, str "" @ client.dll:0xd08df0)
// Reconstructed Source 2 CLabelledDebugHelper methods (7 RVAs in client.dll + 7 twins in server.dll):
//   ~CLabelledDebugHelper (0xa34420, 98 B), DrawText (0xa353c0, 65 B), DrawLine (0xa356b0, 86 B),
//   DrawBox (0xa35b10, 63 B), DrawArc (0xa36130, 109 B), PopDebugScope (0xa361a0, 92 B),
//   DrawSphere (0xa36630, 68 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../../include/source2/tier1_containers.h"
#include "../../include/source2/debug_visualizer.h"

struct DebugConVar_t {
    uint8_t m_OpaqueHeader[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque ConVar base layout up to m_nIntValue (+0x58)
    int32_t m_nIntValue;          // +0x58
};
static_assert(offsetof(DebugConVar_t, m_nIntValue) == 0x58, "DebugConVar_t::m_nIntValue offset");

extern DebugConVar_t* g_pAnimDebugConVar;          // src: client.dll:0x11177f8
extern IDebugOverlaySystem* g_pDebugOverlaySystem; // src: client.dll:0x111bd68

struct DebugScopeEntry_t {
    uint8_t m_OpaqueScope[0x20]; // +0x00..+0x20 // RULE-EXCEPTION: filler-member, opaque debug scope element (sizeof 0x20)
};
static_assert(sizeof(DebugScopeEntry_t) == 0x20, "DebugScopeEntry_t size");

class CDebugScopeVector : public CUtlVector<DebugScopeEntry_t> {
public:
    void ShiftElementsLeft(int elem, int num = 1) {
        int numToMove = m_Size - elem - num;
        if ((numToMove > 0) && (num > 0)) {
            memmove(&Element(elem), &Element(elem + num), static_cast<size_t>(numToMove) * sizeof(DebugScopeEntry_t));
        }
    }

    void Remove(int elem) {
        ShiftElementsLeft(elem);
        --m_Size;
    }
};
static_assert(sizeof(CDebugScopeVector) == 0x18, "CDebugScopeVector size");

extern CDebugScopeVector g_vecDebugScopes; // src: client.dll:0x11178e8

// src: RTTI (.?AVCDebugVisualizerAbsTime@@, client.dll:0xcaaab8)
class CDebugVisualizerAbsTime : public IDebugVisualizer {
public:
    void* m_pDebugContext; // +0x08

    virtual ~CDebugVisualizerAbsTime() override {
        g_pDebugOverlaySystem->ReleaseDebugContext(m_pDebugContext);
    }

    void AddTextOverlay(const void* pPos, float flDuration, const char* pszFmt, ...);
    void AddLineOverlay(float flDuration, const void* pStart, const void* pEnd, const void* pColor, const void* pExtra, const char* pszFmt, ...);
    void AddBoxOverlay(float flDuration, const void* pMin, const void* pMax, const void* pColor, const char* pszFmt, ...);
    void AddArcOverlay(const void* pA, const void* pB, const void* pC, float flRadius, float flAngle, const void* pColor, bool bDepth, const char* pszLabel);
    void AddSphereOverlay(float flDuration, const void* pCenter, float flRadius, const void* pColor, const char* pszFmt, ...);
};
static_assert(sizeof(CDebugVisualizerAbsTime) == 0x10, "CDebugVisualizerAbsTime size");

// src: RTTI (.?AVIAnimationDebugRenderer@@, client.dll:0xcaaae0)
class IAnimationDebugRenderer {
public:
    virtual ~IAnimationDebugRenderer() {}
    virtual void DrawText(const void* pPos, float flDuration, const CUtlString& sLabel) = 0;
    virtual void DrawLine(const void* pStart, const void* pEnd, const void* pColor, const void* pExtra, const CUtlString& sLabel) = 0;
    virtual void DrawBox(const void* pMin, const void* pMax, const void* pColor, const CUtlString& sLabel) = 0;
    virtual void DrawArc(const void* pA, const void* pB, const void* pC, float flRadius, float flAngle, const void* pColor, const CUtlString& sLabel) = 0;
    virtual void DrawSphere(const void* pCenter, float flRadius, const void* pColor, const CUtlString& sLabel) = 0;
    virtual void PopDebugScope() = 0;
};
static_assert(sizeof(IAnimationDebugRenderer) == 0x08, "IAnimationDebugRenderer size");

// src: RTTI (.?AVCLabelledDebugHelper@@, client.dll:0xa34420)
class CLabelledDebugHelper : public CDebugVisualizerAbsTime, public IAnimationDebugRenderer {
public:
    CLabelledDebugHelper();
    virtual ~CLabelledDebugHelper() override = default;

    // client.dll:0xa353c0 (65 B), server.dll:0xb00420 (65 B)
    virtual void DrawText(const void* pPos, float flDuration, const CUtlString& sLabel) override {
        if (g_pAnimDebugConVar->m_nIntValue != 0) {
            AddTextOverlay(pPos, flDuration, "%s", sLabel.Get());
        }
    }

    // client.dll:0xa356b0 (86 B), server.dll:0xb00710 (86 B)
    virtual void DrawLine(const void* pStart, const void* pEnd, const void* pColor, const void* pExtra, const CUtlString& sLabel) override {
        if (g_pAnimDebugConVar->m_nIntValue != 0) {
            AddLineOverlay(0.0f, pStart, pEnd, pColor, pExtra, sLabel.Get());
        }
    }

    // client.dll:0xa35b10 (63 B), server.dll:0xb00b70 (63 B)
    virtual void DrawBox(const void* pMin, const void* pMax, const void* pColor, const CUtlString& sLabel) override {
        AddBoxOverlay(0.0f, pMin, pMax, pColor, sLabel.Get());
    }

    // client.dll:0xa36130 (109 B), server.dll:0xb01190 (109 B)
    virtual void DrawArc(const void* pA, const void* pB, const void* pC, float flRadius, float flAngle, const void* pColor, const CUtlString& sLabel) override {
        if (g_pAnimDebugConVar->m_nIntValue != 0) {
            AddArcOverlay(pA, pB, pC, flRadius, flAngle, pColor, true, sLabel.Get());
        }
    }

    // client.dll:0xa36630 (68 B), server.dll:0xb01690 (68 B)
    virtual void DrawSphere(const void* pCenter, float flRadius, const void* pColor, const CUtlString& sLabel) override {
        AddSphereOverlay(0.0f, pCenter, flRadius, pColor, sLabel.Get());
    }

    // client.dll:0xa361a0 (92 B), server.dll:0xb01200 (92 B)
    virtual void PopDebugScope() override {
        if (g_vecDebugScopes.Count() > 0) {
            g_vecDebugScopes.Remove(g_vecDebugScopes.Count() - 1);
        }
    }
};
static_assert(sizeof(CLabelledDebugHelper) == 0x18, "CLabelledDebugHelper size");

CLabelledDebugHelper::CLabelledDebugHelper() {}
