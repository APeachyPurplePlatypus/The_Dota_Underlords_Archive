#include "source2/mathlib/vector.h"
#include "source2/debug_visualizer.h"
#include "source2/interfaces/idebugoverlay.h"

// src: guess - server.dll:0xb8dfd0, client.dll:0xadc0f0 expand x, y, z, w into a basis.
extern void QuaternionVectors(const Quaternion& orientation, Vector* x, Vector* y, Vector* z);

// src: guess - draw all three axes in the same color.
void IVDebugOverlay::AddQuaternionAxisOverlay(const Vector& origin, const Quaternion& orientation, float size,
                                             int r, int g, int b, int a, bool noDepthTest, float duration)
{
    ColorRGBA_t color(r, g, b, a);
    Vector x, y, z;
    QuaternionVectors(orientation, &x, &y, &z);
    AddAxisOverlay(origin, x, y, z, size, color, color, color, noDepthTest, duration);
}
