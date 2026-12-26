// src: str "C_EnvTimeOfDay2" (datamap_t class name), str member / map names below; FUN_27bca0
// client.dll 0x27bca0 (1745 B): data-description initializer of C_EnvTimeOfDay2 (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 16 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_102d250; // src: client.dll:0x102d250

class C_EnvTimeOfDay2 : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
    void InputRunCommand(inputdata_t& inputdata); // src: client.dll:0x27d1b0
};

datamap_t C_EnvTimeOfDay2::m_DataMap = { nullptr, 0, "C_EnvTimeOfDay2", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_EnvTimeOfDay2>(C_EnvTimeOfDay2*) {
    typedef C_EnvTimeOfDay2 classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_DynamicKeys", 0x6b8, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_DynamicValues", 0x740, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flTimeLastUpdate", 0x1150, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputRunCommand", 0, 1, 8, "RunCommand", nullptr, static_cast<inputfunc_t>(&C_EnvTimeOfDay2::InputRunCommand), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnSunrise", 0x4d8, 1, DataDescFlags(0x16), "OnSunrise", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnSunset", 0x500, 1, DataDescFlags(0x16), "OnSunset", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDayBegin", 0x528, 1, DataDescFlags(0x16), "OnDayBegin", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDayEnd", 0x550, 1, DataDescFlags(0x16), "OnDayEnd", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnNightBegin", 0x578, 1, DataDescFlags(0x16), "OnNightBegin", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnNightEnd", 0x5a0, 1, DataDescFlags(0x16), "OnNightEnd", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDuskBegin", 0x5c8, 1, DataDescFlags(0x16), "OnDuskBegin", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDuskEnd", 0x5f0, 1, DataDescFlags(0x16), "OnDuskEnd", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDawnBegin", 0x618, 1, DataDescFlags(0x16), "OnDawnBegin", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDawnEnd", 0x640, 1, DataDescFlags(0x16), "OnDawnEnd", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnMidDay", 0x668, 1, DataDescFlags(0x16), "OnMidDay", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnMidNight", 0x690, 1, DataDescFlags(0x16), "OnMidNight", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
