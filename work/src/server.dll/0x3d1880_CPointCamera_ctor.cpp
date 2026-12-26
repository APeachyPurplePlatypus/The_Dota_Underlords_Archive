// src: RTTI (.?AVCPointCamera@@, vtable server.dll:0xe1e4e8); schema (work/schemas/server.dll.json: CPointCamera 0x4b0);
//      Source SDK game/server/point_camera.cpp CPointCamera::CPointCamera; server.dll:0x3d1880 (499 B).
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"

struct color32_t {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};
static_assert(sizeof(color32_t) == 4, "color32_t size");
static_assert(alignof(color32_t) == 1, "color32_t align");

template <class Changer = CNetworkVarNoChange>
class CNetworkColor32Base {
public:
    CNetworkColor32Base() {
        *reinterpret_cast<uint32_t*>(&m_Value) = 0;
        Init(0, 0, 0, 0);
    }
    void Init(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 0) {
        SetR(r);
        SetG(g);
        SetB(b);
        SetA(a);
    }
    void SetR(uint8_t val) { SetVal(m_Value.r, val); }
    void SetG(uint8_t val) { SetVal(m_Value.g, val); }
    void SetB(uint8_t val) { SetVal(m_Value.b, val); }
    void SetA(uint8_t val) { SetVal(m_Value.a, val); }

    color32_t m_Value;

private:
    void SetVal(uint8_t& out, const uint8_t& in) {
        if (out != in) {
            Changer::NetworkStateChanged(this);
            out = in;
        }
    }
};

#define CNetworkColor32(name)                                                                                    \
    class NetworkVar_##name {                                                                                    \
    public:                                                                                                      \
        static void NetworkStateChanged(void* pVar) {                                                            \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                        \
    };                                                                                                           \
    CNetworkColor32Base<NetworkVar_##name> name

class CPointCamera : public CBaseEntity {
public:
    typedef CPointCamera ThisClass;

    CPointCamera(); // src: RTTI, server.dll:0x3d1880

    CNetworkVar(float, m_FOV);                   // +0x440
    CNetworkVar(float, m_Resolution);            // +0x444
    CNetworkVar(bool, m_bFogEnable);             // +0x448
    CNetworkColor32(m_FogColor);                 // +0x449
    CNetworkVar(float, m_flFogStart);            // +0x450
    CNetworkVar(float, m_flFogEnd);              // +0x454
    CNetworkVar(float, m_flFogMaxDensity);       // +0x458
    CNetworkVar(bool, m_bActive);                // +0x45c
    CNetworkVar(bool, m_bUseScreenAspectRatio);  // +0x45d
    CNetworkVar(float, m_flAspectRatio);         // +0x460
    CNetworkVar(bool, m_bNoSky);                 // +0x464
    CNetworkVar(float, m_fBrightness);           // +0x468
    CNetworkVar(float, m_flZFar);                // +0x46c
    CNetworkVar(float, m_flZNear);               // +0x470
    CNetworkVar(float, m_flOverrideShadowFarZ);  // +0x474
    CNetworkVar(bool, m_bDofEnabled);            // +0x478
    CNetworkVar(float, m_flDofNearBlurry);       // +0x47c
    CNetworkVar(float, m_flDofNearCrisp);        // +0x480
    CNetworkVar(float, m_flDofFarCrisp);         // +0x484
    CNetworkVar(float, m_flDofFarBlurry);        // +0x488
    CNetworkVar(float, m_flDofTiltToGround);     // +0x48c
    CNetworkVar(float, m_flScreenWindowScale);   // +0x490
    CNetworkVar(float, m_flFogStartMultiplier);  // +0x494
    CNetworkVar(float, m_flFogEndMultiplier);    // +0x498
    float m_TargetFOV;                           // +0x49c
    float m_DegreesPerSecond;                    // +0x4a0
    bool m_bIsOn;                                // +0x4a4
    CPointCamera* m_pNext;                       // +0x4a8
};
static_assert(offsetof(CPointCamera, m_FogColor) == 0x449, "CPointCamera::m_FogColor");
static_assert(offsetof(CPointCamera, m_flFogStart) == 0x450, "CPointCamera::m_flFogStart");
static_assert(offsetof(CPointCamera, m_bIsOn) == 0x4a4, "CPointCamera::m_bIsOn");
static_assert(sizeof(CPointCamera) == 0x4b0, "CPointCamera size");

// server.dll:0x3d1880 (499 B)
CPointCamera::CPointCamera()
    : m_bIsOn(false) {
    m_bFogEnable = false;
    m_fBrightness = -1.0f;
    m_flFogStartMultiplier = 1.0f;
    m_flFogEndMultiplier = 1.0f;
}
