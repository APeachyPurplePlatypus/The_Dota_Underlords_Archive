#pragma once
// src: RTTI (.?AVCNavDraw@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x9e2cb0..0x9e2f09, g_pServerDebugOverlay @ 0x12b6380,
//              vec3_origin @ 0x12557a0, quat_identity @ 0x1134be0,
//              vec3_xaxis/yaxis/zaxis @ 0x1134cb0/0x1134cc0/0x1134cd0);
//      reads client_entities.h read-only.
// Standalone Source 2 server CNavDraw engine debug overlay header.

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

struct NavDrawColor {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};
static_assert(sizeof(NavDrawColor) == 4, "NavDrawColor size");

struct NavDrawQuaternion {
    float x;
    float y;
    float z;
    float w;
};
static_assert(sizeof(NavDrawQuaternion) == 16, "NavDrawQuaternion size");

struct NavDrawMatrix3x4 {
    float m[3][4];
};
static_assert(sizeof(NavDrawMatrix3x4) == 48, "NavDrawMatrix3x4 size");

class IServerDebugOverlay {
public:
    virtual void Do0();  virtual void Do1();  virtual void Do2();  virtual void Do3();
    virtual void Do4();  virtual void Do5();  virtual void Do6();  virtual void Do7();
    virtual void Do8();  virtual void Do9();  virtual void Do10(); virtual void Do11();
    virtual void Do12();
    virtual void AddLineOverlay(const Vector& origin, const Vector& dest, const NavDrawColor& color, bool bNoDepthTest, double flDuration); // slot 13 (+0x68)
    virtual void Do14();
    virtual void AddBoxOverlay(const Vector& origin, const Vector& mins, const Vector& maxs, const NavDrawQuaternion& orientation, const NavDrawColor& color, bool bNoDepthTest, double flDuration); // slot 15 (+0x78)
    virtual void Do16();
    virtual void Do17();
    virtual void AddSphereOverlay(const NavDrawMatrix3x4& transform, float flRadius, const NavDrawColor& color, bool bNoDepthTest, double flDuration); // slot 18 (+0x90)
    virtual void Do19(); virtual void Do20(); virtual void Do21(); virtual void Do22();
    virtual void Do23(); virtual void Do24(); virtual void Do25(); virtual void Do26();
    virtual void Do27(); virtual void Do28(); virtual void Do29(); virtual void Do30();
    virtual void AddAxisOverlay(const Vector& origin, const Vector& xAxis, const Vector& yAxis, const Vector& zAxis, float flSize, const NavDrawColor& colorX, const NavDrawColor& colorY, const NavDrawColor& colorZ, bool bNoDepthTest, double flDuration); // slot 31 (+0xf8)
};

extern IServerDebugOverlay* g_pServerDebugOverlay; // src: server.dll:0x12b6380
extern Vector vec3_origin;                   // src: server.dll:0x12557a0
extern NavDrawQuaternion quat_identity;      // src: server.dll:0x1134be0
extern Vector g_NavAxisX;                    // src: server.dll:0x1134cb0
extern Vector g_NavAxisY;                    // src: server.dll:0x1134cc0
extern Vector g_NavAxisZ;                    // src: server.dll:0x1134cd0

void Server_NavSetIdentityMatrix(NavDrawMatrix3x4& mat); // src: server.dll:0xb8e9b0
float AngleNormalizePositive(float angle);               // src: public Source SDK mathlib.h; server.dll:0xb88b00

// ---- CNavDraw (server.dll engine navigation debug draw adapter) ----
class CNavDraw {
public:
    virtual void DrawBox(const Vector& mins, const Vector& maxs, uint8_t r, uint8_t g, uint8_t b, uint8_t a, bool bNoDepthTest, float flDuration); // server.dll:0x9e2cb0 (134 B)
    virtual void DrawLine(const Vector& start, const Vector& end, uint8_t r, uint8_t g, uint8_t b, uint8_t a, bool bNoDepthTest, float flDuration); // server.dll:0x9e2d40 (98 B)
    virtual void DrawSphere(const Vector& center, float flRadius, uint8_t r, uint8_t g, uint8_t b, uint8_t a, bool bNoDepthTest, float flDuration); // server.dll:0x9e2db0 (201 B)
    virtual void DrawArrow(const Vector& pos, const Vector& dir, float flWidth, const NavDrawColor& color, bool bNoDepthTest, float flDuration);    // src: guess - server.dll:0x9e7490 (604 B, vtable slot 5; draws a 4-line chevron arrow)
    virtual void DrawAxes(const Vector& pos, float flSize, const NavDrawColor& color, bool bNoDepthTest, double flDuration);                        // server.dll:0x9e2ea0 (105 B)
    virtual void DrawArc(const Vector& center, const Vector& normal, float flRadius, float flStartAngle, float flEndAngle, const NavDrawColor& color, bool bNoDepthTest, float flDuration); // src: guess - server.dll:0x9e70b0 (983 B, vtable slot 4; draws a circular arc in 10-degree segments)
};
