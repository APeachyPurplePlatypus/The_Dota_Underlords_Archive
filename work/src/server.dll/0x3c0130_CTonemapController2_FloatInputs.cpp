// src: RTTI CTonemapController2; schema CTonemapController2 exposure fields (+0x440..+0x458);
//      str "InputSetMinExposure", "InputSetMaxExposure", "InputSetPercentTarget", "InputSetPercentBrightPixels",
//      "InputSetMinAverageLuminosity", "InputSetRate", "InputSetAccelerateExposureDown" (datadesc input table)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// Each input converts the variant to a float and assigns the CNetworkVar (work/src/server.dll/include/networkvar.h).
// Replaces the misattributed 0x3c0130_CEnvCubemapFog_FloatInputs.cpp (same seven functions); body from w153's draft
// work/cal/w153_nsc_order/draft_0x3c0130_CTonemapController2_Inputs.cpp.
#include "include/w166_tonemap_controller2.h"

// The input value read as a float (variant conversion at 0x3c2130 into a zeroed local).
static float InputFloat(const CEntityInputData& inputdata) {
    float flValue = 0.0f;
    VariantToFloat(&inputdata.m_Value, &flValue);
    return flValue;
}

// server.dll:0x3c0130 (100 B)
void CTonemapController2::InputSetMinExposure(const CEntityInputData& inputdata) {
    m_flAutoExposureMin = InputFloat(inputdata);
}

// server.dll:0x3c01a0 (100 B)
void CTonemapController2::InputSetMaxExposure(const CEntityInputData& inputdata) {
    m_flAutoExposureMax = InputFloat(inputdata);
}

// server.dll:0x3c0410 (100 B)
void CTonemapController2::InputSetPercentTarget(const CEntityInputData& inputdata) {
    m_flTonemapPercentTarget = InputFloat(inputdata);
}

// server.dll:0x3c0480 (100 B)
void CTonemapController2::InputSetPercentBrightPixels(const CEntityInputData& inputdata) {
    m_flTonemapPercentBrightPixels = InputFloat(inputdata);
}

// server.dll:0x3c04f0 (100 B)
void CTonemapController2::InputSetMinAverageLuminosity(const CEntityInputData& inputdata) {
    m_flTonemapMinAvgLum = InputFloat(inputdata);
}

// server.dll:0x3c0560 (100 B)
void CTonemapController2::InputSetRate(const CEntityInputData& inputdata) {
    m_flRate = InputFloat(inputdata);
}

// server.dll:0x3c05d0 (100 B)
void CTonemapController2::InputSetAccelerateExposureDown(const CEntityInputData& inputdata) {
    m_flAccelerateExposureDown = InputFloat(inputdata);
}
