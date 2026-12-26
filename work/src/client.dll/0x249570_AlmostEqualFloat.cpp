// src: imp:tier0.dll!V_frexpf; the same comparison is expanded in client.dll:0x23ee22, 0x29cdf0, 0x30d310, 0x60ce40, 0x7356c0, 0x765eb0
#include <math.h>

extern "C" __declspec(dllimport) float V_frexpf(float x, int* exp); // src: imp:tier0.dll!V_frexpf

// client.dll:0x249570 (247 B)
// guess: name. Compares the mantissas at the larger exponent; two numbers below 2^-18 count as equal.
bool AlmostEqualFloat(float a, float b, float flTolerance) {
    int nExpA;
    int nExpB;
    float flMantA = V_frexpf(a, &nExpA);
    float flMantB = V_frexpf(b, &nExpB);
    if (nExpA > nExpB) {
        if (nExpA <= -18)
            return true;
        flMantB /= static_cast<float>(1ULL << (nExpA - nExpB));
    } else if (nExpA < nExpB) {
        if (nExpB <= -18)
            return true;
        flMantA /= static_cast<float>(1ULL << (nExpB - nExpA));
    } else if (nExpA == nExpB) {
        if (nExpA <= -18)
            return true;
    }
    return fabsf(flMantA - flMantB) <= flTolerance;
}
