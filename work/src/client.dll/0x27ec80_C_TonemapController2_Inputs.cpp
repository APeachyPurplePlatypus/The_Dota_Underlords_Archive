// src: RTTI (C_TonemapController2 in client.dll); str "SetMinExposure", "SetMaxExposure", "SetPercentTarget",
//      "SetPercentBrightPixels", "SetMinAverageLuminosity", "SetRate", "SetAccelerateExposureDown"
// Input handlers reached through the C_TonemapController2 datadesc table (0x1055508..0x1055778).
// Schema layout: work/schemas/client.dll.json C_TonemapController2 (0x4f8 bytes, base C_BaseEntity 0x4d8).
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_entities.h"
#include "include/client_input_value.h"

class C_TonemapController2 : public C_BaseEntity {
public:
    float m_flAutoExposureMin;             // +0x4d8
    float m_flAutoExposureMax;             // +0x4dc
    float m_flTonemapPercentTarget;        // +0x4e0
    float m_flTonemapPercentBrightPixels;  // +0x4e4
    float m_flTonemapMinAvgLum;            // +0x4e8
    float m_flRate;                        // +0x4ec
    float m_flAccelerateExposureDown;      // +0x4f0 (schema span 8)

    void InputSetMinExposure(const CClientInputData& in);
    void InputSetMaxExposure(const CClientInputData& in);
    void InputSetPercentTarget(const CClientInputData& in);
    void InputSetPercentBrightPixels(const CClientInputData& in);
    void InputSetMinAverageLuminosity(const CClientInputData& in);
    void InputSetRate(const CClientInputData& in);
    void InputSetAccelerateExposureDown(const CClientInputData& in);
};
static_assert(offsetof(C_TonemapController2, m_flAutoExposureMin) == 0x4d8, "m_flAutoExposureMin");
static_assert(offsetof(C_TonemapController2, m_flAccelerateExposureDown) == 0x4f0, "m_flAccelerateExposureDown");

// client.dll:0x27ec80
void C_TonemapController2::InputSetMinExposure(const CClientInputData& in) {
    float v = 0.0f;
    FUN_280720(&in.m_Value, &v);
    if (v != m_flAutoExposureMin)
        m_flAutoExposureMin = v;
}
// client.dll:0x27ecc0
void C_TonemapController2::InputSetMaxExposure(const CClientInputData& in) {
    float v = 0.0f;
    FUN_280720(&in.m_Value, &v);
    if (v != m_flAutoExposureMax)
        m_flAutoExposureMax = v;
}
// client.dll:0x27ed00
void C_TonemapController2::InputSetPercentTarget(const CClientInputData& in) {
    float v = 0.0f;
    FUN_280720(&in.m_Value, &v);
    if (v != m_flTonemapPercentTarget)
        m_flTonemapPercentTarget = v;
}
// client.dll:0x27ed40
void C_TonemapController2::InputSetPercentBrightPixels(const CClientInputData& in) {
    float v = 0.0f;
    FUN_280720(&in.m_Value, &v);
    if (v != m_flTonemapPercentBrightPixels)
        m_flTonemapPercentBrightPixels = v;
}
// client.dll:0x27ed80
void C_TonemapController2::InputSetMinAverageLuminosity(const CClientInputData& in) {
    float v = 0.0f;
    FUN_280720(&in.m_Value, &v);
    if (v != m_flTonemapMinAvgLum)
        m_flTonemapMinAvgLum = v;
}
// client.dll:0x27edc0
void C_TonemapController2::InputSetRate(const CClientInputData& in) {
    float v = 0.0f;
    FUN_280720(&in.m_Value, &v);
    if (v != m_flRate)
        m_flRate = v;
}
// client.dll:0x27ee00
void C_TonemapController2::InputSetAccelerateExposureDown(const CClientInputData& in) {
    float v = 0.0f;
    FUN_280720(&in.m_Value, &v);
    if (v != m_flAccelerateExposureDown)
        m_flAccelerateExposureDown = v;
}
