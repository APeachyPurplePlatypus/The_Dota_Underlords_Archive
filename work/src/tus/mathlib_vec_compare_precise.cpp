// src: server.dll:0x0b4970 & client.dll:0x090880 (43 B leaf, Vector/QAngle operator!=);
//      server.dll:0x0a3960 & client.dll:0x08f040 (43 B leaf, Vector/QAngle operator==).
// Compiled with canonical game flags without /fp:fast (/Ob3 /d2OptimizeMagicStatics-) so
// ucomiss emits jp (NaN-safe comparison) and /fp:fast LTCG callers keep it out-of-line with IPRA.
#include "source2/mathlib/vector.h"

bool Vector::operator!=(const Vector& src) const {
    return (src.x != x) || (src.y != y) || (src.z != z);
}

bool operator!=(const QAngle& a, const QAngle& b) {
    return (b.x != a.x) || (b.y != a.y) || (b.z != a.z);
}

bool operator==(const Vector& a, const Vector& b) {
    return (b.x == a.x) && (b.y == a.y) && (b.z == a.z);
}

bool operator==(const QAngle& a, const QAngle& b) {
    return (b.x == a.x) && (b.y == a.y) && (b.z == a.z);
}
