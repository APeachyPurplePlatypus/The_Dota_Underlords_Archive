#pragma once
// src: public Source SDK mathlib/vector4d.h. Copying goes member by member (server.dll:0x767f6f..0x767fa7).
// tier1/kv3.h has a plain Vector4D without the copy functions for the KeyValues3 code: do not include both.
class Vector4D {
public:
    float x, y, z, w;

    Vector4D() {}
    Vector4D(float fx, float fy, float fz, float fw) : x(fx), y(fy), z(fz), w(fw) {}
    Vector4D(const Vector4D& other) : x(other.x), y(other.y), z(other.z), w(other.w) {}
    Vector4D& operator=(const Vector4D& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};
static_assert(sizeof(Vector4D) == 16, "Vector4D size");

extern const Vector4D vec4_origin; // src: server.dll:0x1255760, four zeros
