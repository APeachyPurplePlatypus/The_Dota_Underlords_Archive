// src: str "CPostProcessController" (datamap_t class name), str member / map names below; FUN_914a10
// server.dll 0x914a10 (2352 B): data-description initializer of CPostProcessController (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 19 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPostProcessController : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputSetLocalContrastStrength(inputdata_t& inputdata); // src: server.dll:0x8080e0
    void InputSetLocalContrastEdgeStrength(inputdata_t& inputdata); // src: server.dll:0x808140
    void InputSetVignetteStart(inputdata_t& inputdata); // src: server.dll:0x3c91d0
    void InputSetVignetteEnd(inputdata_t& inputdata); // src: server.dll:0x915570
    void InputSetVignetteBlurStrength(inputdata_t& inputdata); // src: server.dll:0x9155d0
    void InputSetFadeToBlackStrength(inputdata_t& inputdata); // src: server.dll:0x915630
    void InputSetGrainStrength(inputdata_t& inputdata); // src: server.dll:0x81cf70
    void InputSetTopVignetteStrength(inputdata_t& inputdata); // src: server.dll:0x81cfd0
    void InputSetFadeTime(inputdata_t& inputdata); // src: server.dll:0x81d030
};

datamap_t CPostProcessController::m_DataMap = { nullptr, 0, "CPostProcessController", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPostProcessController>(CPostProcessController*) {
    typedef CPostProcessController classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fLocalContrastStrength", 0x440, 1, DataDescFlags(6), "localcontraststrength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fLocalContrastEdgeStrength", 0x444, 1, DataDescFlags(6), "localcontrastedgestrength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_fVignetteStart", 0x448, 1, DataDescFlags(6), "vignettestart", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_fVignetteEnd", 0x44c, 1, DataDescFlags(6), "vignetteend", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fVignetteBlurStrength", 0x450, 1, DataDescFlags(6), "vignetteblurstrength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fFadeToBlackStrength", 0x454, 1, DataDescFlags(6), "fadetoblackstrength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fGrainStrength", 0x458, 1, DataDescFlags(6), "grainstrength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fTopVignetteStrength", 0x45c, 1, DataDescFlags(6), "topvignettestrength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fFadeTime", 0x460, 1, DataDescFlags(6), "fadetime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetLocalContrastStrength", 0, 1, 8, "SetLocalContrastStrength", nullptr, static_cast<inputfunc_t>(&CPostProcessController::InputSetLocalContrastStrength), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetLocalContrastEdgeStrength", 0, 1, 8, "SetLocalContrastEdgeStrength", nullptr, static_cast<inputfunc_t>(&CPostProcessController::InputSetLocalContrastEdgeStrength), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetVignetteStart", 0, 1, 8, "SetVignetteStart", nullptr, static_cast<inputfunc_t>(&CPostProcessController::InputSetVignetteStart), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetVignetteEnd", 0, 1, 8, "SetVignetteEnd", nullptr, static_cast<inputfunc_t>(&CPostProcessController::InputSetVignetteEnd), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetVignetteBlurStrength", 0, 1, 8, "SetVignetteBlurStrength", nullptr, static_cast<inputfunc_t>(&CPostProcessController::InputSetVignetteBlurStrength), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFadeToBlackStrength", 0, 1, 8, "SetFadeToBlackStrength", nullptr, static_cast<inputfunc_t>(&CPostProcessController::InputSetFadeToBlackStrength), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetGrainStrength", 0, 1, 8, "SetGrainStrength", nullptr, static_cast<inputfunc_t>(&CPostProcessController::InputSetGrainStrength), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetTopVignetteStrength", 0, 1, 8, "SetTopVignetteStrength", nullptr, static_cast<inputfunc_t>(&CPostProcessController::InputSetTopVignetteStrength), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFadeTime", 0, 1, 8, "SetFadeTime", nullptr, static_cast<inputfunc_t>(&CPostProcessController::InputSetFadeTime), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bMaster", 0x464, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
