// src: disasm
#include <cstdint>

struct Vec3Vel {
    float x;
    float y;
    float z;
};

class CEntityVelocity {
public:
    uint32_t m_aPrefix[163]; // +0x000..+0x28b
    Vec3Vel m_vecAbsVelocity;// +0x28c
    uint32_t m_aMid[41];     // +0x298..+0x33b
    uint32_t m_iEFlags;      // +0x33c

    void CalcAbsoluteVelocity();
    const Vec3Vel& GetAbsVelocity();
};

const Vec3Vel& CEntityVelocity::GetAbsVelocity() {
    if (static_cast<bool>((m_iEFlags >> 12) & 1u)) {
        CalcAbsoluteVelocity();
    }
    return m_vecAbsVelocity;
}
