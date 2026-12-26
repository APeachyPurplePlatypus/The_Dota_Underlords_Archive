// src: disasm (server.dll:0x9ddfb0, 410 B; nav/geometry range next to CNavPhysicsInterface 0x9dd620);
//      public Source SDK mathlib/vector2d.h (Vector2D + vec2_origin).
// Reconstructed Source 2 server ClipSegment2DToHalfPlane (server.dll:0x9ddfb0, 410 B).

#include "source2/mathlib_types.h"

extern Vector2D vec2_origin; // src: server.dll:0x1134ba0 (.data)

static inline Vector2D operator-(const Vector2D& a, const Vector2D& b) {
    Vector2D r = { a.x - b.x, a.y - b.y };
    return r;
}

static inline Vector2D operator+(const Vector2D& a, const Vector2D& b) {
    Vector2D r = { a.x + b.x, a.y + b.y };
    return r;
}

static inline Vector2D operator*(const Vector2D& a, float s) {
    Vector2D r = { a.x * s, a.y * s };
    return r;
}

static inline Vector2D operator/(const Vector2D& a, float s) {
    Vector2D r = { a.x / s, a.y / s };
    return r;
}

static inline float DotProduct2D(const Vector2D& a, const Vector2D& b) {
    return a.x * b.x + a.y * b.y;
}

static inline void Assign2D(Vector2D& dst, const Vector2D& src) {
    dst.x = src.x;
    dst.y = src.y;
}

// src: guess - clip 2D line segment [vStart, vEnd] against half-plane Dot(p - vPlanePt, vNormal) + flOffset >= 0 (server.dll:0x9ddfb0, 410 B)
void ClipSegment2DToHalfPlane(const Vector2D& vNormal, const Vector2D& vPlanePt, Vector2D& vStart, Vector2D& vEnd, float flOffset) {
    float dStart = DotProduct2D(vStart - vPlanePt, vNormal) + flOffset;
    float dEnd = DotProduct2D(vEnd - vPlanePt, vNormal) + flOffset;

    if (dStart >= 0.0f) {
        if (dEnd < 0.0f) {
            Assign2D(vEnd, vStart + (vEnd - vStart) * dStart / (dStart - dEnd));
        }
    } else if (dEnd >= 0.0f) {
        Assign2D(vStart, vEnd + (vStart - vEnd) * dEnd / (dEnd - dStart));
    } else {
        Assign2D(vStart, vec2_origin);
        Assign2D(vEnd, vec2_origin);
    }
}
