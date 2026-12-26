// src: str "CTimerEntity" (datamap_t class name), str member / map names below; FUN_87e9d0
// server.dll 0x87e9d0 (2240 B): data-description initializer of CTimerEntity (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 18 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CTimerEntity : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputRefireTime(inputdata_t& inputdata); // src: server.dll:0x87f820
    void InputFireTimer(inputdata_t& inputdata); // src: server.dll:0x87f4a0
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x87f690
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x87f730
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x87f750
    void InputAddToTimer(inputdata_t& inputdata); // src: server.dll:0x87f9b0
    void InputResetTimer(inputdata_t& inputdata); // src: server.dll:0x87f900
    void InputSubtractFromTimer(inputdata_t& inputdata); // src: server.dll:0x87fa10
};

datamap_t CTimerEntity::m_DataMap = { nullptr, 0, "CTimerEntity", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CTimerEntity>(CTimerEntity*) {
    typedef CTimerEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iDisabled", 0x4b8, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flInitialDelay", 0x4bc, 1, DataDescFlags(6), "InitialDelay", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flRefireTime", 0x4c0, 1, DataDescFlags(6), "RefireTime", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUpDownState", 0x4c4, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputRefireTime", 0, 1, DataDescFlags(8), "RefireTime", nullptr, static_cast<inputfunc_t>(&CTimerEntity::InputRefireTime), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputFireTimer", 0, 1, DataDescFlags(8), "FireTimer", nullptr, static_cast<inputfunc_t>(&CTimerEntity::InputFireTimer), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, DataDescFlags(8), "Enable", nullptr, static_cast<inputfunc_t>(&CTimerEntity::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, DataDescFlags(8), "Disable", nullptr, static_cast<inputfunc_t>(&CTimerEntity::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, DataDescFlags(8), "Toggle", nullptr, static_cast<inputfunc_t>(&CTimerEntity::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputAddToTimer", 0, 1, DataDescFlags(8), "AddToTimer", nullptr, static_cast<inputfunc_t>(&CTimerEntity::InputAddToTimer), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputResetTimer", 0, 1, DataDescFlags(8), "ResetTimer", nullptr, static_cast<inputfunc_t>(&CTimerEntity::InputResetTimer), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSubtractFromTimer", 0, 1, DataDescFlags(8), "SubtractFromTimer", nullptr, static_cast<inputfunc_t>(&CTimerEntity::InputSubtractFromTimer), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iUseRandomTime", 0x4c8, 1, DataDescFlags(0xe), "UseRandomTime", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLowerRandomBound", 0x4cc, 1, DataDescFlags(0xe), "LowerRandomBound", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flUpperRandomBound", 0x4d0, 1, DataDescFlags(0xe), "UpperRandomBound", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnTimer", 0x440, 1, DataDescFlags(0x16), "OnTimer", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnTimerHigh", 0x468, 1, DataDescFlags(0x16), "OnTimerHigh", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnTimerLow", 0x490, 1, DataDescFlags(0x16), "OnTimerLow", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
