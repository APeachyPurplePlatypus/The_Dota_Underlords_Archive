#pragma once
// src: RTTI CPoseController; schema (work/schemas/server.dll.json: CPoseController 0x490, 14 fields, base CBaseEntity 0x440);
//      datadesc at server.dll:0x8fffe5 ("RandomizeFMod"); Source SDK point_posecontroller.cpp.
// Own declaration with the networked scalars as networked variables (networkvar.h); the shared server_pose_controller.h
// (frozen) declares them as plain members.
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "networkvar.h"
#include "w165_entity_input.h"

extern "C" __declspec(dllimport) int RandomInt(int iMinVal, int iMaxVal);           // src: imp:vstdlib.dll!RandomInt
extern "C" __declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal); // src: imp:vstdlib.dll!RandomFloat

// src: tier0 basetypes.h (CS:GO-era): the float clamp is fpmax/fpmin, the generic one is the template Clamp
inline float fpmin(float a, float b) { return (a < b) ? a : b; }
inline float fpmax(float a, float b) { return (a > b) ? a : b; }
inline float clamp(float val, float minVal, float maxVal) {
    val = fpmax(minVal, val);
    val = fpmin(maxVal, val);
    return val;
}

enum PoseController_FModType_t {
    POSECONTROLLER_FMODTYPE_NONE = 0,
    POSECONTROLLER_FMODTYPE_SINE,
    POSECONTROLLER_FMODTYPE_SQUARE,
    POSECONTROLLER_FMODTYPE_TRIANGLE,
    POSECONTROLLER_FMODTYPE_SAWTOOTH,
    POSECONTROLLER_FMODTYPE_NOISE,
    POSECONTROLLER_FMODTYPE_TOTAL,
};

class CPoseController : public CBaseEntity {
public:
    typedef CPoseController ThisClass;

    void InputRandomizeFMod(CEntityInputData& inputdata); // server.dll:0x9014c0

    void SetFModType(int nType) {
        if (nType < 0 || nType >= POSECONTROLLER_FMODTYPE_TOTAL)
            return;
        m_nFModType = nType;
    }
    void SetFModTimeOffset(float fFModTimeOffset) { m_fFModTimeOffset = clamp(fFModTimeOffset, -1.0f, 1.0f); }
    void SetFModRate(float fFModRate) { m_fFModRate = clamp(fFModRate, -10.0f, 10.0f); }
    void SetFModAmplitude(float fFModAmplitude) { m_fFModAmplitude = clamp(fFModAmplitude, 0.0f, 10.0f); }

    CNetworkVar(bool, m_bPoseValueParity);       // +0x440
    CNetworkVar(float, m_fPoseValue);            // +0x444
    CNetworkVar(float, m_fInterpolationDuration);// +0x448
    CNetworkVar(bool, m_bInterpolationWrap);     // +0x44c
    CNetworkVar(float, m_fCycleFrequency);       // +0x450
    CNetworkVar(int32_t, m_nFModType);           // +0x454
    CNetworkVar(float, m_fFModTimeOffset);       // +0x458
    CNetworkVar(float, m_fFModRate);             // +0x45c
    CNetworkVar(float, m_fFModAmplitude);        // +0x460
};
static_assert(offsetof(CPoseController, m_fPoseValue) == 0x444, "CPoseController::m_fPoseValue");
static_assert(offsetof(CPoseController, m_nFModType) == 0x454, "CPoseController::m_nFModType");
static_assert(offsetof(CPoseController, m_fFModAmplitude) == 0x460, "CPoseController::m_fFModAmplitude");
