// src: RTTI (.?AVCPointCamera@@); schema (work/schemas/server.dll.json: CPointCamera sizeof 0x4b0,
//      base CBaseEntity 0x440, m_bActive +0x45c, m_bIsOn +0x4a4);
//      datadesc (server.dll:0x3d2150): str "InputSetOnAndTurnOthersOff", "InputSetOff",
//      "InputForceActive", "InputForceInactive"; str "point_camera" @ 0xe1cda8.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"
#undef CNetworkVar
#include "include/networkvar.h"

extern bool IsEntityNetworkable(CBaseEntity* pEntity); // src: guess - server.dll:0xb19590 (entity-is-live check)
static int32_t s_nUpdateTransmitStateDepth;            // src: server.dll:0x1298bdc

inline CBaseEntity* FindEntityByClassname(CBaseEntity* pStartEntity, const char* pszName) {
    CEntityByClassnameIterator iter(pStartEntity, pszName, 0, 0);
    return iter.Next();
}

class CPointCamera : public CBaseEntity {
public:
    typedef CPointCamera ThisClass;

    float m_FOV;                      // +0x440
    float m_Resolution;               // +0x444
    bool m_bFogEnable;                // +0x448
    Color m_FogColor;                 // +0x449
    float m_flFogStart;               // +0x450
    float m_flFogEnd;                 // +0x454
    float m_flFogMaxDensity;          // +0x458
    CNetworkVar(bool, m_bActive);     // +0x45c
    bool m_bUseScreenAspectRatio;     // +0x45d
    float m_flAspectRatio;            // +0x460
    bool m_bNoSky;                    // +0x464
    float m_fBrightness;              // +0x468
    float m_flZFar;                   // +0x46c
    float m_flZNear;                  // +0x470
    float m_flOverrideShadowFarZ;     // +0x474
    bool m_bDofEnabled;               // +0x478
    float m_flDofNearBlurry;          // +0x47c
    float m_flDofNearCrisp;           // +0x480
    float m_flDofFarCrisp;            // +0x484
    float m_flDofFarBlurry;           // +0x488
    float m_flDofTiltToGround;        // +0x48c
    float m_flScreenWindowScale;      // +0x490
    float m_flFogStartMultiplier;     // +0x494
    float m_flFogEndMultiplier;       // +0x498
    float m_TargetFOV;                // +0x49c
    float m_DegreesPerSecond;         // +0x4a0
    bool m_bIsOn;                     // +0x4a4
    CPointCamera* m_pNext;            // +0x4a8

    void SetActive(bool bActive);
    void InputSetOnAndTurnOthersOff(inputdata_t& inputdata); // src: server.dll:0x3d1e80 (214 B)
    void InputSetOff(inputdata_t& inputdata);                // src: server.dll:0x3d1f70 (116 B)
    void InputForceActive(inputdata_t& inputdata);           // src: server.dll:0x3d1ff0 (208 B)
    void InputForceInactive(inputdata_t& inputdata);         // src: server.dll:0x3d20c0 (128 B)
};
static_assert(offsetof(CPointCamera, m_FOV) == 0x440, "CPointCamera::m_FOV");
static_assert(offsetof(CPointCamera, m_bActive) == 0x45c, "CPointCamera::m_bActive");
static_assert(offsetof(CPointCamera, m_bIsOn) == 0x4a4, "CPointCamera::m_bIsOn");
static_assert(offsetof(CPointCamera, m_pNext) == 0x4a8, "CPointCamera::m_pNext");
static_assert(sizeof(CPointCamera) == 0x4b0, "CPointCamera size");

void CPointCamera::SetActive(bool bActive) {
    if (m_bActive != bActive) {
        m_bActive = bActive;
        if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
            ++s_nUpdateTransmitStateDepth;
            UpdateTransmitState();
            --s_nUpdateTransmitStateDepth;
        }
    }
}

// server.dll:0x3d1e80 (214 B)
void CPointCamera::InputSetOnAndTurnOthersOff(inputdata_t& inputdata) {
    CBaseEntity* pCurEntity = nullptr;
    do {
        pCurEntity = FindEntityByClassname(pCurEntity, "point_camera");
        if (pCurEntity) {
            CPointCamera* pCamera = static_cast<CPointCamera*>(pCurEntity);
            pCamera->m_bIsOn = false;
            if (IsEntityNetworkable(pCamera)) {
                pCamera->SetActive(false);
            }
        }
    } while (pCurEntity);
    m_bIsOn = true;
}

// server.dll:0x3d1f70 (116 B)
void CPointCamera::InputSetOff(inputdata_t& inputdata) {
    m_bIsOn = false;
    if (IsEntityNetworkable(this)) {
        SetActive(false);
    }
}

// server.dll:0x3d1ff0 (208 B)
void CPointCamera::InputForceActive(inputdata_t& inputdata) {
    CBaseEntity* pCurEntity = nullptr;
    do {
        pCurEntity = FindEntityByClassname(pCurEntity, "point_camera");
        if (pCurEntity) {
            CPointCamera* pCamera = static_cast<CPointCamera*>(pCurEntity);
            pCamera->m_bActive = false;
        }
    } while (pCurEntity);
    m_bIsOn = true;
    m_bActive = true;
    UpdateTransmitState();
}

// server.dll:0x3d20c0 (128 B)
void CPointCamera::InputForceInactive(inputdata_t& inputdata) {
    m_bIsOn = false;
    if (IsEntityNetworkable(this)) {
        SetActive(false);
    }
    UpdateTransmitState();
}
