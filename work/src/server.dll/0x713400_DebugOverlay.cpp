#include "source2/mathlib_types.h"
#include "source2/debug_visualizer.h"
#include "source2/interfaces/idebugoverlay.h"

// src: guess - server.dll:0xb8d7c0, client.dll:0xadb7b0
extern void QuaternionMatrix(const Quaternion& rotation, matrix3x4_t& matrix);

// src: guess - pass the quaternion's up and left axes to the debug overlay's slot 33.
void IVDebugOverlay::AddOrientedCircleOverlay(const Vector& vOrigin, const Quaternion& orientation, float flRadius, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) {
    matrix3x4_t matrix;
    QuaternionMatrix(orientation, matrix);
    const Vector up{matrix[0][2], matrix[1][2], matrix[2][2]};
    const Vector left{matrix[0][1], matrix[1][1], matrix[2][1]};
    AddOrientedCircleOverlayColor(vOrigin, up, left, flRadius, ColorRGBA_t(r, g, b, a), bNoDepthTest, flDuration);
}
