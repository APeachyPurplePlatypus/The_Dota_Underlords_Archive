// Source 2 mathlib triangle barycentric coordinates helper (used by GJK simplex solver).
// src: server.dll:0xb91b60 / client.dll:0xae0be0 (695 B, exact twin).

#include "source2/mathlib_types.h"
#include "source2/mathlib/vector4d.h"
#include "source2/mathlib/vector_inlines.h"

// server.dll:0xb91b60 (695 B), client.dll:0xae0be0 (695 B) guess: name
void ComputeTriangleBarycentric(Vector4D& out, const Vector& v1, const Vector& v2, const Vector& v3, const Vector& pt) {
    Vector ap = v1 - pt;
    Vector bp = v2 - pt;
    Vector cp = v3 - pt;
    Vector ab, ac, n, t0, t1, t2;
    VectorSubtract(v2, v1, ab);
    VectorSubtract(v3, v1, ac);
    CrossProduct(ab, ac, n);
    CrossProduct(bp, cp, t0);
    CrossProduct(cp, ap, t1);
    CrossProduct(ap, bp, t2);
    out.x = DotProduct(t0, n);
    out.y = DotProduct(t1, n);
    out.z = DotProduct(t2, n);
    out.w = n.y * n.y + n.x * n.x + n.z * n.z;
}
