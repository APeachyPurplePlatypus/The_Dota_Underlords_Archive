// src: called by the steering of an agent (server.dll:0x9f1e21); public SDK mathlib/vector2d.h
// server.dll:0xbc6720 (342 B): push away from a list of segments. guess: name and parameter names
#include <math.h>
#include "source2/mathlib/vector.h"

struct Vector2D { // public SDK vector2d.h: with its constructors, which put the result behind a hidden pointer
    Vector2D() {}
    Vector2D(float X, float Y) : x(X), y(Y) {}
    Vector2D(const Vector2D& vOther) : x(vOther.x), y(vOther.y) {}
    float LengthSqr() const { return x * x + y * y; }
    Vector2D operator-(const Vector2D& v) const { return Vector2D(x - v.x, y - v.y); }
    Vector2D operator*(float fl) const { return Vector2D(x * fl, y * fl); }
    Vector2D& operator+=(const Vector2D& v) { x += v.x; y += v.y; return *this; }

    float x, y;
};

extern const Vector2D vec2_origin; // src: server.dll:0x1255748
void CalcClosestPointOnLineSegment2D(const Vector2D& P, const Vector2D& vLineA, const Vector2D& vLineB, Vector2D& vClosest, float* t);

static inline float Max(float a, float b) { return a > b ? a : b; }

struct NavSegment_t { // guess: name
    Vector m_vStart;
    Vector m_vEnd;
};

static inline const Vector2D& AsVector2D(const Vector& v) { return reinterpret_cast<const Vector2D&>(v); } // public SDK Vector::AsVector2D

// server.dll:0xbc6720
Vector2D ComputePushFromSegments(float flStrength, int nCount, const NavSegment_t* pSegments, const Vector2D& vPos, float flRadius, float flMinDist) {
    Vector2D vPush = vec2_origin;
    float flRadiusSqr = flRadius * flRadius;
    for (int i = 0; i < nCount; ++i) {
        Vector2D vClosest;
        CalcClosestPointOnLineSegment2D(vPos, AsVector2D(pSegments[i].m_vStart), AsVector2D(pSegments[i].m_vEnd), vClosest, nullptr);
        Vector2D vDelta = vPos - vClosest;
        float flDistSqr = vDelta.LengthSqr();
        if (flDistSqr < flRadiusSqr) {
            float flDist = sqrtf(flDistSqr);
            Vector2D vDir = vDelta * (1.0f / flDist);
            float flClamped = Max(flDist, flMinDist);
            vPush += vDir * (flStrength / (flClamped * flClamped));
        }
    }
    return vPush;
}
