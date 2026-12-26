// src: disasm server.dll:0x712b10..0x713850 & client.dll:0x6db5a0..0x6dc2e0 (21 pairs = 42 rows).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/debug_overlay_wrappers_g14.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // kv3.h: Vector, QAngle and Color come from client_entities.h
#include "source2/interfaces/iresourcesystem.h"
#include "source2/tier1/resourcename.h"

void IVDebugOverlay::AddOrientedQuadOverlay(const Vector& vOrigin, const QAngle& qAngles, const Vector& vExtents, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x712b10, client.dll:0x6db5a0 (202 B x2)
    Vector vForward;
    Vector vRight;
    Vector vUp;
    DebugOverlayAngleVectors(qAngles, &vForward, &vRight, &vUp);
    AddOrientedQuadOverlayColor(vOrigin, vUp, vRight, vExtents, ColorRGBA_t(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a)), bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddAxesQuadOverlay(const Vector& vOrigin, const Vector& vAxis1, const Vector& vAxis2, float flScale, int r, int g, int b, int a, float flDuration) { // src: server.dll:0x712be0, client.dll:0x6db670 (103 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddAxesQuadOverlayColor(vOrigin, vAxis1, vAxis2, flScale, color, flDuration);
}

void IVDebugOverlay::AddScreenRectOverlay(const Vector& vMins, const Vector& vMaxs, int r, int g, int b, int a, float flDuration) { // src: server.dll:0x712db0, client.dll:0x6db840 (122 B x2)
    DebugOverlayRect_t rect;
    rect.m_nX = static_cast<int32_t>(vMins.x);
    rect.m_nY = static_cast<int32_t>(vMins.y);
    rect.m_nWidth = static_cast<int32_t>(vMaxs.x - vMins.x);
    rect.m_nHeight = static_cast<int32_t>(vMaxs.y - vMins.y);
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddScreenRectOverlayColor(rect, color, flDuration);
}

void IVDebugOverlay::AddLineOverlay(const Vector& vOrigin, const Vector& vDest, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x712e30, client.dll:0x6db8c0 (80 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddLineOverlayColor(vOrigin, vDest, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddLineOverlayAlpha(const Vector& vOrigin, const Vector& vDest, int r, int g, int b, int a, float flDuration) { // src: server.dll:0x712e80, client.dll:0x6db910 (67 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddLineOverlayAlphaColor(vOrigin, vDest, color, flDuration);
}

void IVDebugOverlay::AddBoxOverlayFull(const Vector& vOrigin, const Vector& vMins, const Vector& vMaxs, const Vector& vAngles, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x712ed0, client.dll:0x6db960 (111 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddBoxOverlayColor(vOrigin, vMins, vMaxs, vAngles, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddBoxOverlay(const Vector& vMins, const Vector& vMaxs, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x712f40, client.dll:0x6db9d0 (116 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddBoxOverlayColor(g_vecDebugOverlayOrigin, vMins, vMaxs, g_angDebugOverlayZero, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddCircleTransformOverlay(const Vector& vOrigin, float flRadius, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x712fc0, client.dll:0x6dba50 (185 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    DebugOverlayMatrix3x4_t mat;
    DebugOverlaySetIdentityMatrix(mat);
    mat.m_flMatVal[0][3] = vOrigin.x;
    mat.m_flMatVal[1][3] = vOrigin.y;
    mat.m_flMatVal[2][3] = vOrigin.z;
    AddCircleTransformOverlayColor(mat, flRadius, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddConeTransformOverlay(const Vector& vOrigin, const QAngle& qAngles, float flRadius, float flHeight, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x713080, client.dll:0x6dbb10 (183 B x2)
    DebugOverlayMatrix3x4_t mat;
    DebugOverlayAngleMatrix(qAngles, vOrigin, mat);
    AddConeTransformOverlayColor(mat, flRadius, flHeight, ColorRGBA_t(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a)), bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddCoordFrameOverlay(const Vector& vOrigin, const QAngle& qAngles, float flScale, bool bNoDepthTest, float flDuration) { // src: server.dll:0x713140, client.dll:0x6dbbd0 (91 B x2)
    DebugOverlayMatrix3x4_t mat;
    DebugOverlayAngleMatrix(qAngles, vOrigin, mat);
    AddCoordFrameTransformOverlay(mat, flScale, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddCrossOverlay(const Vector& vOrigin, float flSize, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x7131a0, client.dll:0x6dbc30 (83 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddCrossOverlayColor(vOrigin, flSize, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddTriangleOverlay(const Vector& vP1, const Vector& vP2, const Vector& vP3, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x713390, client.dll:0x6dbe20 (101 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddTriangleOverlayColor(vP1, vP2, vP3, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddCross3DOverlay(const Vector& vOrigin, float flSize, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x713520, client.dll:0x6dbfb0 (83 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddCross3DOverlayColor(vOrigin, flSize, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddHorzArrowOverlay(const Vector& vStart, const Vector& vEnd, float flWidth, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x713580, client.dll:0x6dc010 (101 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddHorzArrowOverlayColor(vStart, vEnd, flWidth, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddYawArrowOverlay(const Vector& vStart, float flYaw, float flLength, float flWidth, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x7135f0, client.dll:0x6dc080 (116 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddYawArrowOverlayColor(vStart, flYaw, flLength, flWidth, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddVertArrowOverlay(const Vector& vStart, const Vector& vEnd, float flWidth, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x713670, client.dll:0x6dc100 (101 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddVertArrowOverlayColor(vStart, vEnd, flWidth, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddCapsuleOverlay(const Vector& vStart, const Vector& vEnd, float flRadius, float flHeight, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x7136e0, client.dll:0x6dc170 (116 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddCapsuleOverlayColor(vStart, vEnd, flRadius, flHeight, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddCylinderOverlay(const Vector& vStart, const Vector& vEnd, float flRadius, float flHeight, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x713760, client.dll:0x6dc1f0 (116 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddCylinderOverlayColor(vStart, vEnd, flRadius, flHeight, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddSphereOverlay(const Vector& vOrigin, const Vector& vAngles, float flRadius, int nTheta, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) { // src: server.dll:0x7137e0, client.dll:0x6dc270 (112 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddSphereOverlayColor(vOrigin, vAngles, flRadius, nTheta, color, bNoDepthTest, flDuration);
}

void IVDebugOverlay::AddTextOverlay(const Vector& vOrigin, const void* pAlign, const void* pOffset, const void* pFlags, const char* pszText, int r, int g, int b, int a, float flDuration) { // src: server.dll:0x713850, client.dll:0x6dc2e0 (114 B x2)
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    AddTextOverlayColor(vOrigin, pAlign, pOffset, pFlags, pszText, color, flDuration);
}

// guess: name. A texture by its name, null when the name has another type.
static inline HRenderTexture FindOrRegisterTexture(IResourceSystem* pResourceSystem, const CResourceName& name) {
    if (!name.IsEmpty() && name.IsType(RESOURCE_TYPE_TEXTURE))
        return pResourceSystem->FindOrRegisterResourceByName(name, true);
    return nullptr;
}

// server.dll:0x712c50, client.dll:0x6db6e0 (340 B)
void IVDebugOverlay::AddTexturedScreenRectOverlay(const char* pszTexture, const Vector& vMins, const Vector& vMaxs, int r, int g, int b, int a, const void* pUnk4, const void* pUnk5, float flDuration) {
    HRenderTexture hTexture = FindOrRegisterTexture(g_pResourceSystem, CResourceName(pszTexture));
    DebugOverlayRect_t rect;
    rect.m_nX = static_cast<int32_t>(vMins.x);
    rect.m_nY = static_cast<int32_t>(vMins.y);
    rect.m_nWidth = static_cast<int32_t>(vMaxs.x - vMins.x);
    rect.m_nHeight = static_cast<int32_t>(vMaxs.y - vMins.y);
    AddTexturedScreenRectOverlayColor(hTexture, rect, ColorRGBA_t(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a)), pUnk4, pUnk5, flDuration);
}
