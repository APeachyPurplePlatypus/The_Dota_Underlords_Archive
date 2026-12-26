#pragma once
// src: schema fogparams_t field names/offsets (work/schemas/client.dll.json); the shared
//      source2/client_entities.h fogparams_t types the floats as uint32_t, but the client
//      C_FogController code assigns them with compare-on-change semantics (client.dll:0x28a570),
//      so this local variant wraps them in CNetworkVarT. Layout is identical (0x60 bytes).
#include "../../../include/source2/client_entities.h"
#include "c_env_volumetric_fog_inputs.h"

inline bool operator!=(const Color& a, const Color& b) {
    return *reinterpret_cast<const int*>(&a) != *reinterpret_cast<const int*>(&b);
}

struct fogparams_client_t {
    void* m_pVTable;                            // +0x00
    Vector dirPrimary;                          // +0x08
    CNetworkVarT<Color> colorPrimary;           // +0x14
    CNetworkVarT<Color> colorSecondary;         // +0x18
    CNetworkVarT<Color> colorPrimaryLerpTo;     // +0x1c
    CNetworkVarT<Color> colorSecondaryLerpTo;   // +0x20
    CNetworkVarT<float> start;                  // +0x24
    CNetworkVarT<float> end;                    // +0x28
    CNetworkVarT<float> farz;                   // +0x2c
    CNetworkVarT<float> maxdensity;             // +0x30
    CNetworkVarT<float> exponent;               // +0x34
    CNetworkVarT<float> HDRColorScale;          // +0x38
    CNetworkVarT<float> skyboxFogFactor;        // +0x3c
    CNetworkVarT<float> skyboxFogFactorLerpTo;  // +0x40
    CNetworkVarT<float> startLerpTo;            // +0x44
    CNetworkVarT<float> endLerpTo;              // +0x48
    CNetworkVarT<float> maxdensityLerpTo;       // +0x4c
    CNetworkVarT<float> lerptime;               // +0x50
    CNetworkVarT<float> duration;               // +0x54
    bool enable;                                // +0x58
    bool blend;                                 // +0x59
    bool m_bNoReflectionFog;                    // +0x5a
    bool m_bFogPadding;                         // +0x5b
    uint32_t m_nFogReserved;                    // +0x5c
};
static_assert(sizeof(fogparams_client_t) == 0x60, "fogparams_client_t size");
static_assert(offsetof(fogparams_client_t, skyboxFogFactorLerpTo) == 0x40, "skyboxFogFactorLerpTo");

class C_FogController : public C_BaseEntity {
public:
    fogparams_client_t m_fog;      // +0x4d8
    bool m_bUseAngles;             // +0x538
    int32_t m_iChangedVariables;   // +0x53c

    void FUN_28a570(CEntityKeyValues* pKeyValues); // vtable slot 7, src: client.dll:0x28a570
    void SetLerpValues();                          // src: client.dll:0x28b080
};
static_assert(offsetof(C_FogController, m_fog) == 0x4d8, "C_FogController::m_fog");
static_assert(offsetof(C_FogController, m_iChangedVariables) == 0x53c, "C_FogController::m_iChangedVariables");

extern void FUN_a69540(CEntityInstance* pThis, CEntityKeyValues* pKeyValues); // src: client.dll:0xa69540
