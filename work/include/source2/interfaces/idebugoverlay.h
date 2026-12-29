#pragma once
// src: verified against matched server.dll:0x712b10..0x713850 & client.dll:0x6db5a0..0x6dc2e0
//      (work/include/source2/debug_overlay_wrappers_g14.h), server_nav_draw.h (slot 31),
//      and live Windows call-site verification on server.dll:0x12b6380 (217 KB) and
//      client.dll:0x118e7d0 (58 KB) for slots 48, 50, 51, 52, 53, 59, 63.

#include <stdint.h>

#ifndef SOURCE2_IVDEBUGOVERLAY_DEFINED
#define SOURCE2_IVDEBUGOVERLAY_DEFINED

struct Vector;
struct Vector2D;
struct ColorRGBA_t;
struct Quaternion;
struct DebugOverlayRect_t;
struct DebugOverlayMatrix3x4_t;

class IVDebugOverlay {
public:
    // src: guess - server.dll:0x7132a0, client.dll:0x6dbd30, single-color wrapper for slot 31
    void AddQuaternionAxisOverlay(const Vector& origin, const Quaternion& orientation, float size,
                                  int r, int g, int b, int a, bool noDepthTest, float duration);

    // src: guess - server.dll:0x713400, client.dll:0x6dbe90, quaternion wrapper for slot 33
    void AddOrientedCircleOverlay(const Vector& origin, const Quaternion& orientation, float radius,
                                  int r, int g, int b, int a, bool noDepthTest, float duration);

    virtual void DoSlot0() = 0;
    virtual void DoSlot1() = 0;
    virtual void DoSlot2() = 0;
    virtual void DoSlot3() = 0;
    virtual void DoSlot4() = 0;
    virtual void DoSlot5() = 0;
    virtual void DoSlot6() = 0;
    virtual void DoSlot7() = 0;
    virtual void DoSlot8() = 0;
    virtual void DoSlot9() = 0;
    virtual void DoSlot10() = 0;
    virtual void DoSlot11() = 0;
    virtual void DoSlot12() = 0;
    virtual void AddLineOverlayColor(const Vector& vOrigin, const Vector& vDest, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                                                        // slot 13 (+0x68)
    virtual void AddLineOverlayAlphaColor(const Vector& vOrigin, const Vector& vDest, const ColorRGBA_t& color, double flDuration) = 0;                                                                        // slot 14 (+0x70)
    virtual void AddBoxOverlayColor(const Vector& vOrigin, const Vector& vMins, const Vector& vMaxs, const Vector& vAngles, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;               // slot 15 (+0x78)
    virtual void DoSlot16() = 0;
    virtual void DoSlot17() = 0;
    virtual void AddCircleTransformOverlayColor(const DebugOverlayMatrix3x4_t& transform, float flRadius, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                                 // slot 18 (+0x90)
    virtual void DoSlot19() = 0;
    virtual void AddConeTransformOverlayColor(const DebugOverlayMatrix3x4_t& transform, float flRadius, float flHeight, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                   // slot 20 (+0xa0)
    virtual void DoSlot21() = 0;
    virtual void AddOrientedQuadOverlayColor(const Vector& vOrigin, const Vector& vUp, const Vector& vRight, const Vector& vExtents, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;      // slot 22 (+0xb0)
    // slot 23 (+0xb8): server.dll:0x722002..0x72204c passes an int as the second argument and a char buffer as the third. guess: name
    virtual void AddTextOverlayAtLine(const Vector& vOrigin, int nLine, const char* pszText, float flMaxDistance, const ColorRGBA_t& color, double flDuration) = 0;
    // slot 24 (+0xc0): server.dll:0xa03ffd, 0xa04053 passes screen pos (20, 20), line offset (0/1), text, scale (1.0f), color, duration (25.0). guess: name
    virtual void AddScreenTextOverlayAtLine(const Vector2D& vScreenPos, int nLineOffset, const char* pszText, float flScale, const ColorRGBA_t& color, double flDuration) = 0;
    virtual void DoSlot25() = 0;
    virtual void DoSlot26() = 0;
    virtual void AddScreenRectOverlayColor(const DebugOverlayRect_t& rect, const ColorRGBA_t& color, double flDuration) = 0;                                                                                   // slot 27 (+0xd8)
    virtual void AddCoordFrameTransformOverlay(const DebugOverlayMatrix3x4_t& transform, float flScale, bool bNoDepthTest, double flDuration) = 0;                                                             // slot 28 (+0xe0)
    virtual void AddCrossOverlayColor(const Vector& vOrigin, float flSize, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                                                                // slot 29 (+0xe8)
    virtual void AddCrossBoxOverlayColor(const Vector& vOrigin, const Vector& vMins, const Vector& vMaxs, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                                 // slot 30 (+0xf0)
    virtual void AddAxisOverlay(const Vector& vOrigin, const Vector& vX, const Vector& vY, const Vector& vZ, float flSize, const ColorRGBA_t& cX, const ColorRGBA_t& cY, const ColorRGBA_t& cZ, bool bNoDepthTest, double flDuration) = 0; // slot 31 (+0xf8)
    virtual void AddTriangleOverlayColor(const Vector& vP1, const Vector& vP2, const Vector& vP3, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                                         // slot 32 (+0x100)
    virtual void AddOrientedCircleOverlayColor(const Vector& origin, const Vector& up, const Vector& left, float radius,
                                               const ColorRGBA_t& color, bool noDepthTest, double duration) = 0; // slot 33 (+0x108)
    virtual void AddCross3DOverlayColor(const Vector& vOrigin, float flSize, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                                                              // slot 34 (+0x110)
    virtual void AddHorzArrowOverlayColor(const Vector& vStart, const Vector& vEnd, float flWidth, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                                        // slot 35 (+0x118)
    virtual void AddYawArrowOverlayColor(const Vector& vStart, float flYaw, float flLength, float flWidth, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                                // slot 36 (+0x120)
    virtual void AddVertArrowOverlayColor(const Vector& vStart, const Vector& vEnd, float flWidth, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                                        // slot 37 (+0x128)
    virtual void DoSlot38() = 0;
    virtual void AddCapsuleOverlayColor(const Vector& vStart, const Vector& vEnd, float flRadius, float flHeight, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                         // slot 39 (+0x138)
    virtual void AddCylinderOverlayColor(const Vector& vStart, const Vector& vEnd, float flRadius, float flHeight, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                        // slot 40 (+0x140)
    virtual void DoSlot41() = 0;
    virtual void DoSlot42() = 0;
    virtual void DoSlot43() = 0;
    virtual void DoSlot44() = 0;
    virtual void AddSphereOverlayColor(const Vector& vOrigin, const Vector& vAngles, float flRadius, int nTheta, const ColorRGBA_t& color, bool bNoDepthTest, double flDuration) = 0;                          // slot 45 (+0x168)
    virtual void AddTextOverlayColor(const Vector& vOrigin, const void* pAlign, const void* pOffset, const void* pFlags, const char* pszText, const ColorRGBA_t& color, double flDuration) = 0;                // slot 46 (+0x170)
    virtual void DoSlot47() = 0;
    virtual void AddBoxOverlayLegacy(const Vector& vOrigin, const Vector& vMins, const Vector& vMaxs, const void* pAngles, int r, int g, int b, int a, double flDuration) = 0;                                 // slot 48 (+0x180) // src: guess - server.dll:0x7480c4
    virtual void DoSlot49() = 0;
    virtual void AddSphereOverlay(const Vector& vOrigin, float flRadius, int nTheta, int nPhi, int r, int g, int b, int a, double flDuration, bool bUnknown10, bool bUnknown11) = 0; // slot 50 (+0x190): public Source SDK ivdebugoverlay.h, plus two flags whose names are guesses; read at all 13 calls, server.dll:0x87c0ff, 0x94ead7, 0x9502ab, 0x97abf0, 0x97bdfb
    virtual void AddTriangleOverlayRGB(const Vector& vP1, const Vector& vP2, const Vector& vP3, int r, int g, int b, int a, bool bNoDepthTest, double flDuration) = 0;                                         // slot 51 (+0x198) // src: guess - server.dll:0x815222
    virtual void AddLineOverlayAlphaRGB(const Vector& vOrigin, const Vector& vDest, int r, int g, int b, int a, bool bNoDepthTest, double flDuration) = 0;                                                     // slot 52 (+0x1a0) // src: guess - server.dll:0x95020a
    virtual void AddLineOverlayRGB(const Vector& vOrigin, const Vector& vDest, int r, int g, int b, bool bNoDepthTest, double flDuration) = 0;                                                                 // slot 53 (+0x1a8) // src: guess - server.dll:0x3a9fc0 (49 callers)
    virtual void DoSlot54() = 0;
    virtual void DoSlot55() = 0;
    virtual void DoSlot56() = 0;
    virtual void DoSlot57() = 0;
    virtual void DoSlot58() = 0;
    virtual void AddTextOverlay(const Vector& vOrigin, double flDuration, const char* pszFmt, ...) = 0;                                                                                                        // slot 59 (+0x1d8) // src: guess - server.dll:0x2b1c9b (15 callers)
    virtual void DoSlot60() = 0;
    virtual void DoSlot61() = 0;
    virtual void DoSlot62() = 0;
    virtual void AddScreenTextOverlay(float flXPos, float flYPos, float flDuration, int r, int g, int b, int a, const char* pszText) = 0;                                                                      // slot 63 (+0x1f8) // src: guess - server.dll:0x3fe2dc

    // guess: name. src: server.dll:0x721fb0, client.dll:0x090460
    void AddTextOverlayAtLinef(const Vector& vOrigin, int nLine, float flMaxDistance, int r, int g, int b, int a, double flDuration,
                               const char* pszFormat, ...);
    // guess: name. White text at line 0. src: client.dll:0x8acbc0
    void AddTextOverlayf(const Vector& vOrigin, double flDuration, const char* pszFormat, ...);
};

extern IVDebugOverlay* g_pDebugOverlay; // src: server.dll:0x12b6380, client.dll:0x118e7d0

#endif // SOURCE2_IVDEBUGOVERLAY_DEFINED
