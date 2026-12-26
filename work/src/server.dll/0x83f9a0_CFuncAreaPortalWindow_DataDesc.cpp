// src: str "CFuncAreaPortalWindow" (datamap_t class name), str member / map names below; FUN_83f9a0
// server.dll 0x83f9a0 (1039 B): data-description initializer of CFuncAreaPortalWindow (base map CFuncAreaPortalBase at 0x119ed90).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 8 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CFuncAreaPortalBase : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CFuncAreaPortalWindow : public CFuncAreaPortalBase {
public:
    static datamap_t m_DataMap;
    void InputSetFadeStartDistance(inputdata_t& inputdata); // src: server.dll:0x840350
    void InputSetFadeEndDistance(inputdata_t& inputdata); // src: server.dll:0x8403b0
};

datamap_t CFuncAreaPortalWindow::m_DataMap = { nullptr, 0, "CFuncAreaPortalWindow", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CFuncAreaPortalWindow>(CFuncAreaPortalWindow*) {
    typedef CFuncAreaPortalWindow classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CFuncAreaPortalBase::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_portalNumber", 0x638, 1, DataDescFlags(0x4006), "portalnumber", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeStartDist", 0x648, 1, DataDescFlags(6), "FadeStartDist", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeDist", 0x64c, 1, DataDescFlags(6), "FadeDist", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTranslucencyLimit", 0x650, 1, DataDescFlags(6), "TranslucencyLimit", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iBackgroundBModelName", 0x658, 1, DataDescFlags(6), "BackgroundBModel", nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFadeStartDistance", 0, 1, DataDescFlags(8), "SetFadeStartDistance", nullptr, static_cast<inputfunc_t>(&CFuncAreaPortalWindow::InputSetFadeStartDistance), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFadeEndDistance", 0, 1, DataDescFlags(8), "SetFadeEndDistance", nullptr, static_cast<inputfunc_t>(&CFuncAreaPortalWindow::InputSetFadeEndDistance), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_iBackgroundModelIndex", 0x660, 1, DataDescFlags(0), nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
