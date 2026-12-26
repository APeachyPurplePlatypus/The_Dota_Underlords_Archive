// src: Source 2 mathlib/mathlib.cpp (verified via server.dll:0xb8a110..0xb8fce0 & client.dll:0xad6dd0..0xae0240 mirrors)

#include <math.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) float V_logf(float x);
__declspec(dllimport) float V_powf(float x, float y);
__declspec(dllimport) float V_atan2f(float y, float x);
}

static constexpr float M_PI_F = 3.14159265358979323846f;
static constexpr float kRad2Deg = 180.0f / M_PI_F;

class Vector {
public:
    float x, y, z;
};

class QAngle {
public:
    float x, y, z;
};

class Color {
public:
    uint8_t r, g, b, a;
};

struct matrix3x4_t {
    float m_flMatVal[3][4];
    float* operator[](int i) { return m_flMatVal[i]; }
    const float* operator[](int i) const { return m_flMatVal[i]; }
};

extern float VectorNormalize(Vector& v);

static inline float DotProduct(const Vector& a, const Vector& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline float Clamp01(float x) {
    if (x < 0.0f) x = 0.0f;
    if (x > 1.0f) x = 1.0f;
    return x;
}

static inline float Bias_Inline(float x, float biasAmt) {
    static float lastAmt = -1.0f;
    static float lastExponent = 0.0f;
    if (lastAmt != biasAmt) {
        lastExponent = V_logf(biasAmt) * -1.4427f;
    }
    return V_powf(x, lastExponent);
}

static inline float SrgbToLinearChannel(float x) {
    x = Clamp01(x);
    if (x <= 0.04045f) {
        return x / 12.92f;
    }
    return V_powf((x + 0.055f) / 1.055f, 2.4f);
}

// server.dll:0xb8a110 (115 B), client.dll:0xad6dd0 (115 B)
float CalcDistanceToPlane(const Vector& P, const Vector& vPlaneNormal, const Vector& vPlanePoint) {
    Vector vNorm = vPlaneNormal;
    VectorNormalize(vNorm);
    Vector vDelta = { P.x - vPlanePoint.x, P.y - vPlanePoint.y, P.z - vPlanePoint.z };
    return fabsf(DotProduct(vDelta, vNorm));
}

// server.dll:0xb8b210 (217 B), client.dll:0xad84f0 (217 B)
float Gain(float x, float biasAmt) {
    if (x < 0.5f) {
        return 0.5f * Bias_Inline(2.0f * x, 1.0f - biasAmt);
    } else {
        return 1.0f - 0.5f * Bias_Inline(2.0f - 2.0f * x, 1.0f - biasAmt);
    }
}

// server.dll:0xb8b2f0 (344 B), client.dll:0xad8cd0 (344 B)
void HSVtoRGB(const Vector& hsv, Vector& rgb) {
    if (hsv.y == 0.0f) {
        float v = hsv.z;
        rgb.x = v;
        rgb.y = v;
        rgb.z = v;
        return;
    }
    float h = hsv.x;
    if (h == 360.0f) {
        h = 0.0f;
    }
    h /= 60.0f;
    int i = static_cast<int>(h);
    float f = h - static_cast<float>(i);
    float v = hsv.z;
    float s = hsv.y;
    float p = v * (1.0f - s);
    float q = v * (1.0f - (s * f));
    float t = v * (1.0f - (s * (1.0f - f)));
    switch (i) {
        case 0: rgb.x = v; rgb.y = t; rgb.z = p; break;
        case 1: rgb.x = q; rgb.y = v; rgb.z = p; break;
        case 2: rgb.x = p; rgb.y = v; rgb.z = t; break;
        case 3: rgb.x = p; rgb.y = q; rgb.z = v; break;
        case 4: rgb.x = t; rgb.y = p; rgb.z = v; break;
        case 5: rgb.x = v; rgb.y = p; rgb.z = q; break;
    }
}

// server.dll:0xb8b530 (280 B)
void Hermite_Spline3D(const Vector& p0, const Vector& p1, const Vector& d0, const Vector& d1, float t, Vector& output) {
    float tSqr = t * t;
    float tCube = tSqr * t;
    float b1 = 2.0f * tCube - 3.0f * tSqr + 1.0f;
    float b2 = 1.0f - b1;
    float b3 = tCube - 2.0f * tSqr + t;
    float b4 = tCube - tSqr;

    output.x = p0.x * b1;
    output.y = p0.y * b1;
    output.z = p0.z * b1;
    output.x += p1.x * b2;
    output.y += p1.y * b2;
    output.z += p1.z * b2;
    output.x += d0.x * b3;
    output.y += d0.y * b3;
    output.z += d0.z * b3;
    output.x += d1.x * b4;
    output.y += d1.y * b4;
    output.z += d1.z * b4;
}

// server.dll:0xb8c030 (287 B), client.dll:0xad9950 (287 B)
void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles) {
    float forward[3] = { matrix[0][0], matrix[1][0], matrix[2][0] };
    float left[3] = { matrix[0][1], matrix[1][1], matrix[2][1] };
    float up[3] = { 0.0f, 0.0f, matrix[2][2] };

    float xyDist = sqrtf(forward[0] * forward[0] + forward[1] * forward[1]);
    if (xyDist > 0.001f) {
        angles.y = V_atan2f(forward[1], forward[0]) * kRad2Deg;
        angles.x = V_atan2f(-forward[2], xyDist) * kRad2Deg;
        angles.z = V_atan2f(left[2], up[2]) * kRad2Deg;
    } else {
        angles.y = V_atan2f(-left[0], left[1]) * kRad2Deg;
        angles.x = V_atan2f(-forward[2], xyDist) * kRad2Deg;
        angles.z = 0.0f;
    }
}

// server.dll:0xb8fce0 (322 B), client.dll:0xae00b0 (322 B)
Vector SrgbColorToLinearVector(const Color& c) {
    Vector out;
    out.x = static_cast<float>(c.r) / 255.0f;
    out.y = static_cast<float>(c.g) / 255.0f;
    out.z = static_cast<float>(c.b) / 255.0f;
    out.x = SrgbToLinearChannel(out.x);
    out.y = SrgbToLinearChannel(out.y);
    out.z = SrgbToLinearChannel(out.z);
    return out;
}

// client.dll:0xae0240 (85 B)
float LinearToSrgbChannel(float x) {
    x = Clamp01(x);
    if (x <= 0.0031308f) {
        return x * 12.92f;
    }
    return V_powf(x, 1.0f / 2.4f) * 1.055f - 0.055f;
}
