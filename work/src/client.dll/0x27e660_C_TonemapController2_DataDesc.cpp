// src: str "C_TonemapController2" (datamap_t class name), str member / map names below; FUN_27e660
// client.dll 0x27e660 (915 B): data-description initializer of C_TonemapController2 (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 16 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_TonemapController2 : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
    void InputEnable(inputdata_t& inputdata); // src: client.dll:0x74100
    void InputDisable(inputdata_t& inputdata); // src: client.dll:0x74100
    void InputSetMinExposure(inputdata_t& inputdata); // src: client.dll:0x27ec80
    void InputSetMaxExposure(inputdata_t& inputdata); // src: client.dll:0x27ecc0
    void InputSetPercentTarget(inputdata_t& inputdata); // src: client.dll:0x27ed00
    void InputSetPercentBrightPixels(inputdata_t& inputdata); // src: client.dll:0x27ed40
    void InputSetMinAverageLuminosity(inputdata_t& inputdata); // src: client.dll:0x27ed80
    void InputSetRate(inputdata_t& inputdata); // src: client.dll:0x27edc0
    void InputSetAccelerateExposureDown(inputdata_t& inputdata); // src: client.dll:0x27ee00
};

datamap_t C_TonemapController2::m_DataMap = { nullptr, 0, "C_TonemapController2", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_TonemapController2>(C_TonemapController2*) {
    typedef C_TonemapController2 classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&C_TonemapController2::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&C_TonemapController2::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMinExposure", 0, 1, 8, "SetMinExposure", nullptr, static_cast<inputfunc_t>(&C_TonemapController2::InputSetMinExposure), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMaxExposure", 0, 1, 8, "SetMaxExposure", nullptr, static_cast<inputfunc_t>(&C_TonemapController2::InputSetMaxExposure), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetPercentTarget", 0, 1, 8, "SetPercentTarget", nullptr, static_cast<inputfunc_t>(&C_TonemapController2::InputSetPercentTarget), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetPercentBrightPixels", 0, 1, 8, "SetPercentBrightPixels", nullptr, static_cast<inputfunc_t>(&C_TonemapController2::InputSetPercentBrightPixels), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMinAverageLuminosity", 0, 1, 8, "SetMinAverageLuminosity", nullptr, static_cast<inputfunc_t>(&C_TonemapController2::InputSetMinAverageLuminosity), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetRate", 0, 1, 8, "SetRate", nullptr, static_cast<inputfunc_t>(&C_TonemapController2::InputSetRate), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetAccelerateExposureDown", 0, 1, 8, "SetAccelerateExposureDown", nullptr, static_cast<inputfunc_t>(&C_TonemapController2::InputSetAccelerateExposureDown), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAutoExposureMin", 0x4d8, 1, DataDescFlags(6), "MinExposure", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAutoExposureMax", 0x4dc, 1, DataDescFlags(6), "MaxExposure", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTonemapPercentTarget", 0x4e0, 1, DataDescFlags(6), "percent_target", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTonemapPercentBrightPixels", 0x4e4, 1, DataDescFlags(6), "percent_bright_pixels", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTonemapMinAvgLum", 0x4e8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flRate", 0x4ec, 1, DataDescFlags(6), "rate", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAccelerateExposureDown", 0x4f0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
