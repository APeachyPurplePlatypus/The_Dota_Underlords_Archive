// src: str "CMaterialModifyControl" (datamap_t class name), str member / map names below; FUN_88f130
// server.dll 0x88f130 (1868 B): data-description initializer of CMaterialModifyControl (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 16 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CMaterialModifyControl : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void SetMaterialVar(inputdata_t& inputdata); // src: server.dll:0x88f9d0
    void SetMaterialVarToCurrentTime(inputdata_t& inputdata); // src: server.dll:0x88faa0
    void InputStartAnimSequence(inputdata_t& inputdata); // src: server.dll:0x88fb80
    void InputStartFloatLerp(inputdata_t& inputdata); // src: server.dll:0x88fe30
};

datamap_t CMaterialModifyControl::m_DataMap = { nullptr, 0, "CMaterialModifyControl", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CMaterialModifyControl>(CMaterialModifyControl*) {
    typedef CMaterialModifyControl classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_szMaterialName", 0x440, 255, DataDescFlags(6), "materialName", nullptr, nullptr, nullptr, 255, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_szMaterialVar", 0x53f, 255, DataDescFlags(6), "materialVar", nullptr, nullptr, nullptr, 255, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_szMaterialVarValue", 0x63e, 255, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 255, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iFrameStart", 0x740, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iFrameEnd", 0x744, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bWrap", 0x748, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFramerate", 0x74c, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNewAnimCommandsSemaphore", 0x750, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFloatLerpStartValue", 0x754, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFloatLerpEndValue", 0x758, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFloatLerpTransitionTime", 0x75c, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nModifyMode", 0x760, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "SetMaterialVar", 0, 1, DataDescFlags(8), "SetMaterialVar", nullptr, static_cast<inputfunc_t>(&CMaterialModifyControl::SetMaterialVar), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "SetMaterialVarToCurrentTime", 0, 1, DataDescFlags(8), "SetMaterialVarToCurrentTime", nullptr, static_cast<inputfunc_t>(&CMaterialModifyControl::SetMaterialVarToCurrentTime), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputStartAnimSequence", 0, 1, DataDescFlags(8), "StartAnimSequence", nullptr, static_cast<inputfunc_t>(&CMaterialModifyControl::InputStartAnimSequence), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputStartFloatLerp", 0, 1, DataDescFlags(8), "StartFloatLerp", nullptr, static_cast<inputfunc_t>(&CMaterialModifyControl::InputStartFloatLerp), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
