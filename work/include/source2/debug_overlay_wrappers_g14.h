#pragma once
// src: disasm server.dll:0x712b10, 0x712be0, 0x712db0, 0x712e30, 0x712e80, 0x712ed0, 0x712f40,
//             0x712fc0, 0x713080, 0x713140, 0x7131a0, 0x713390, 0x713520, 0x713580,
//             0x7135f0, 0x713670, 0x7136e0, 0x713760, 0x7137e0, 0x713850 &
//             client.dll twins 0x6db5a0..0x6dc2e0 (20 pairs = 40 rows);
//      reads frozen source2/debug_visualizer.h & source2/client_entities.h read-only.
// Canonical Source 2 IVDebugOverlay legacy RGBA-int wrapper methods header.

#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/debug_visualizer.h"
#include "source2/resource_strong_handle.h"

typedef CWeakHandle<InfoForResourceTypeCTextureBase> HRenderTexture; // src: str "HRenderTexture"

struct DebugOverlayRect_t {
    int32_t m_nX;      // +0x00
    int32_t m_nY;      // +0x04
    int32_t m_nWidth;  // +0x08
    int32_t m_nHeight; // +0x0c
};
static_assert(sizeof(DebugOverlayRect_t) == 16, "DebugOverlayRect_t size");

struct DebugOverlayMatrix3x4_t {
    float m_flMatVal[3][4];
};
static_assert(sizeof(DebugOverlayMatrix3x4_t) == 48, "DebugOverlayMatrix3x4_t size");

extern const Vector g_vecDebugOverlayOrigin; // src: server.dll:0x12557a0, client.dll:0x1120080
extern const Vector g_angDebugOverlayZero;   // src: server.dll:0x1134be0, client.dll:0x10044c0

extern void DebugOverlayAngleVectors(const QAngle& angles, Vector* pForward, Vector* pRight, Vector* pUp); // src: server.dll:0xb8dfd0, client.dll:0xb57400
extern void DebugOverlayAngleMatrix(const QAngle& angles, const Vector& position, DebugOverlayMatrix3x4_t& matrix); // src: server.dll:0xb8da10, client.dll:0xb56e40
extern void DebugOverlaySetIdentityMatrix(DebugOverlayMatrix3x4_t& matrix); // src: server.dll:0xb8e9b0, client.dll:0xb57de0

class IVDebugOverlay {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    // slot 13 (+0x68)
    virtual void AddLineOverlayColor(const Vector& vOrigin, const Vector& vDest, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    // slot 14 (+0x70)
    virtual void AddLineOverlayAlphaColor(const Vector& vOrigin, const Vector& vDest, const ColorRGBA_t& color, double flDuration);
    // slot 15 (+0x78)
    virtual void AddBoxOverlayColor(const Vector& vOrigin, const Vector& vMins, const Vector& vMaxs, const Vector& vAngles, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    virtual void v16(); virtual void v17();
    // slot 18 (+0x90)
    virtual void AddCircleTransformOverlayColor(const DebugOverlayMatrix3x4_t& transform, float flRadius, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    virtual void v19();
    // slot 20 (+0xa0)
    virtual void AddConeTransformOverlayColor(const DebugOverlayMatrix3x4_t& transform, float flRadius, float flHeight, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    // slot 21 (+0xa8) guess: names, server.dll:0x712d85; the two pointers are passed on from the wrapper, their meaning is not known
    virtual void AddTexturedScreenRectOverlayColor(HRenderTexture hTexture, const DebugOverlayRect_t& rect, const ColorRGBA_t& color, const void* pUnk4, const void* pUnk5, double flDuration);
    // slot 22 (+0xb0)
    virtual void AddOrientedQuadOverlayColor(const Vector& vOrigin, const Vector& vUp, const Vector& vRight, const Vector& vExtents, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    // slot 23 (+0xb8)
    virtual void AddAxesQuadOverlayColor(const Vector& vOrigin, const Vector& vAxis1, const Vector& vAxis2, float flScale, const ColorRGBA_t& color, double flDuration);
    virtual void v24(); virtual void v25(); virtual void v26();
    // slot 27 (+0xd8)
    virtual void AddScreenRectOverlayColor(const DebugOverlayRect_t& rect, const ColorRGBA_t& color, double flDuration);
    // slot 28 (+0xe0)
    virtual void AddCoordFrameTransformOverlay(const DebugOverlayMatrix3x4_t& transform, float flScale, bool bNoDepthTest, double flDuration);
    // slot 29 (+0xe8)
    virtual void AddCrossOverlayColor(const Vector& vOrigin, float flSize, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    // slot 30 (+0xf0)
    virtual void AddCrossBoxOverlayColor(const Vector& vOrigin, const Vector& vMins, const Vector& vMaxs, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    virtual void v31();
    // slot 32 (+0x100)
    virtual void AddTriangleOverlayColor(const Vector& vP1, const Vector& vP2, const Vector& vP3, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    virtual void v33();
    // slot 34 (+0x110)
    virtual void AddCross3DOverlayColor(const Vector& vOrigin, float flSize, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    // slot 35 (+0x118)
    virtual void AddHorzArrowOverlayColor(const Vector& vStart, const Vector& vEnd, float flWidth, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    // slot 36 (+0x120)
    virtual void AddYawArrowOverlayColor(const Vector& vStart, float flYaw, float flLength, float flWidth, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    // slot 37 (+0x128)
    virtual void AddVertArrowOverlayColor(const Vector& vStart, const Vector& vEnd, float flWidth, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    virtual void v38();
    // slot 39 (+0x138)
    virtual void AddCapsuleOverlayColor(const Vector& vStart, const Vector& vEnd, float flRadius, float flHeight, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    // slot 40 (+0x140)
    virtual void AddCylinderOverlayColor(const Vector& vStart, const Vector& vEnd, float flRadius, float flHeight, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    // slot 45 (+0x168)
    virtual void AddSphereOverlayColor(const Vector& vOrigin, const Vector& vAngles, float flRadius, int nTheta, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration);
    // slot 46 (+0x170)
    virtual void AddTextOverlayColor(const Vector& vOrigin, const void* pAlign, const void* pOffset, const void* pFlags, const char* pszText, const ColorRGBA_t& color, double flDuration);

    void AddOrientedQuadOverlay(const Vector& vOrigin, const QAngle& qAngles, const Vector& vExtents, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddAxesQuadOverlay(const Vector& vOrigin, const Vector& vAxis1, const Vector& vAxis2, float flScale, int r, int g, int b, int a, float flDuration);
    void AddScreenRectOverlay(const Vector& vMins, const Vector& vMaxs, int r, int g, int b, int a, float flDuration);
    void AddTexturedScreenRectOverlay(const char* pszTexture, const Vector& vMins, const Vector& vMaxs, int r, int g, int b, int a, const void* pUnk4, const void* pUnk5, float flDuration); // guess: name
    void AddLineOverlay(const Vector& vOrigin, const Vector& vDest, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddLineOverlayAlpha(const Vector& vOrigin, const Vector& vDest, int r, int g, int b, int a, float flDuration);
    void AddBoxOverlayFull(const Vector& vOrigin, const Vector& vMins, const Vector& vMaxs, const Vector& vAngles, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddBoxOverlay(const Vector& vMins, const Vector& vMaxs, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddCircleTransformOverlay(const Vector& vOrigin, float flRadius, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddCircleTransformOverlay(const Vector& vOrigin, float flRadius, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) { // src: inlined in server.dll:0xa3f6e0
        DebugOverlayMatrix3x4_t mat;
        DebugOverlaySetIdentityMatrix(mat);
        mat.m_flMatVal[0][3] = vOrigin.x;
        mat.m_flMatVal[1][3] = vOrigin.y;
        mat.m_flMatVal[2][3] = vOrigin.z;
        AddCircleTransformOverlayColor(mat, flRadius, color, bNoDepthTest, flDuration);
    }
    void AddConeTransformOverlay(const Vector& vOrigin, const QAngle& qAngles, float flRadius, float flHeight, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddCoordFrameOverlay(const Vector& vOrigin, const QAngle& qAngles, float flScale, bool bNoDepthTest, float flDuration);
    void AddCrossOverlay(const Vector& vOrigin, float flSize, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddTriangleOverlay(const Vector& vP1, const Vector& vP2, const Vector& vP3, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddCross3DOverlay(const Vector& vOrigin, float flSize, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddHorzArrowOverlay(const Vector& vStart, const Vector& vEnd, float flWidth, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddYawArrowOverlay(const Vector& vStart, float flYaw, float flLength, float flWidth, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddVertArrowOverlay(const Vector& vStart, const Vector& vEnd, float flWidth, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddCapsuleOverlay(const Vector& vStart, const Vector& vEnd, float flRadius, float flHeight, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddCylinderOverlay(const Vector& vStart, const Vector& vEnd, float flRadius, float flHeight, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddSphereOverlay(const Vector& vOrigin, const Vector& vAngles, float flRadius, int nTheta, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
    void AddTextOverlay(const Vector& vOrigin, const void* pAlign, const void* pOffset, const void* pFlags, const char* pszText, int r, int g, int b, int a, float flDuration);
};
