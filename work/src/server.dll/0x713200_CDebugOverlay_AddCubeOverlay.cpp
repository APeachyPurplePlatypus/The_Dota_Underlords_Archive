// src: disasm (server.dll:0x713200, 151 B)
#include <cstdint>

struct Vector3_713200 {
    float x, y, z;
    Vector3_713200(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct Color4_713200 {
    uint8_t r, g, b, a;
    Color4_713200(int cr, int cg, int cb, int ca)
        : r(static_cast<uint8_t>(cr)), g(static_cast<uint8_t>(cg)), b(static_cast<uint8_t>(cb)), a(static_cast<uint8_t>(ca)) {}
};

class CDebugOverlay_713200 {
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0;
    virtual void AddBoxOverlay(const Vector3_713200& origin, const Vector3_713200& mins, const Vector3_713200& maxs, const Color4_713200& color, bool bNoDepth, double flDuration) = 0; // +0xf0 (slot 30)

    void AddCubeOverlay(const Vector3_713200& origin, float flHalfExtent, int r, int g, int b, int a, bool bNoDepth, float flDuration);
};

void CDebugOverlay_713200::AddCubeOverlay(const Vector3_713200& origin, float flHalfExtent, int r, int g, int b, int a, bool bNoDepth, float flDuration) {
    AddBoxOverlay(
        origin,
        Vector3_713200(-flHalfExtent, -flHalfExtent, -flHalfExtent),
        Vector3_713200(flHalfExtent, flHalfExtent, flHalfExtent),
        Color4_713200(r, g, b, a),
        bNoDepth,
        static_cast<double>(flDuration));
}
