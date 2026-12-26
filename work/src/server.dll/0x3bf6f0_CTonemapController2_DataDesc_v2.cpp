// src: str "CTonemapController2" (datamap_t class name), str member / map names below; FUN_3bf6f0
// Supersedes 0x3bf6f0_CTonemapController2_DataDesc.cpp (same code; that file's static table left the later entries as zeros).
// server.dll 0x3bf6f0 (915 B): data-description initializer of CTonemapController2 (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 16 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


class CTonemapController2 : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x3c0210
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x3c0310
    void InputSetMinExposure(inputdata_t& inputdata); // src: server.dll:0x3c0130
    void InputSetMaxExposure(inputdata_t& inputdata); // src: server.dll:0x3c01a0
    void InputSetPercentTarget(inputdata_t& inputdata); // src: server.dll:0x3c0410
    void InputSetPercentBrightPixels(inputdata_t& inputdata); // src: server.dll:0x3c0480
    void InputSetMinAverageLuminosity(inputdata_t& inputdata); // src: server.dll:0x3c04f0
    void InputSetRate(inputdata_t& inputdata); // src: server.dll:0x3c0560
    void InputSetAccelerateExposureDown(inputdata_t& inputdata); // src: server.dll:0x3c05d0
};

datamap_t CTonemapController2::m_DataMap = { nullptr, 0, "CTonemapController2", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CTonemapController2>(CTonemapController2*) {
    typedef CTonemapController2 classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CTonemapController2::InputEnable), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CTonemapController2::InputDisable), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMinExposure", 0, 1, 8, "SetMinExposure", nullptr, static_cast<inputfunc_t>(&CTonemapController2::InputSetMinExposure), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMaxExposure", 0, 1, 8, "SetMaxExposure", nullptr, static_cast<inputfunc_t>(&CTonemapController2::InputSetMaxExposure), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetPercentTarget", 0, 1, 8, "SetPercentTarget", nullptr, static_cast<inputfunc_t>(&CTonemapController2::InputSetPercentTarget), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetPercentBrightPixels", 0, 1, 8, "SetPercentBrightPixels", nullptr, static_cast<inputfunc_t>(&CTonemapController2::InputSetPercentBrightPixels), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMinAverageLuminosity", 0, 1, 8, "SetMinAverageLuminosity", nullptr, static_cast<inputfunc_t>(&CTonemapController2::InputSetMinAverageLuminosity), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetRate", 0, 1, 8, "SetRate", nullptr, static_cast<inputfunc_t>(&CTonemapController2::InputSetRate), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetAccelerateExposureDown", 0, 1, 8, "SetAccelerateExposureDown", nullptr, static_cast<inputfunc_t>(&CTonemapController2::InputSetAccelerateExposureDown), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAutoExposureMin", 0x440, 1, DataDescFlags(6), "MinExposure", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAutoExposureMax", 0x444, 1, DataDescFlags(6), "MaxExposure", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTonemapPercentTarget", 0x448, 1, DataDescFlags(6), "percent_target", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTonemapPercentBrightPixels", 0x44c, 1, DataDescFlags(6), "percent_bright_pixels", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTonemapMinAvgLum", 0x450, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flRate", 0x454, 1, DataDescFlags(6), "rate", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAccelerateExposureDown", 0x458, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
