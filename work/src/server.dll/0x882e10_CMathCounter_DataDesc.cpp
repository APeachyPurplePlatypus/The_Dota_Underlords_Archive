// src: str "CMathCounter" (datamap_t class name), str member / map names below; FUN_882e10
// server.dll 0x882e10 (2776 B): data-description initializer of CMathCounter (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 23 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CMathCounter : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputAdd(inputdata_t& inputdata); // src: server.dll:0x883ea0
    void InputDivide(inputdata_t& inputdata); // src: server.dll:0x883f30
    void InputMultiply(inputdata_t& inputdata); // src: server.dll:0x884030
    void InputSetValue(inputdata_t& inputdata); // src: server.dll:0x8840c0
    void InputSetValueNoFire(inputdata_t& inputdata); // src: server.dll:0x884120
    void InputSubtract(inputdata_t& inputdata); // src: server.dll:0x884200
    void InputSetHitMax(inputdata_t& inputdata); // src: server.dll:0x883da0
    void InputSetHitMin(inputdata_t& inputdata); // src: server.dll:0x883e20
    void InputGetValue(inputdata_t& inputdata); // src: server.dll:0x884290
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x884350
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x884360
};

datamap_t CMathCounter::m_DataMap = { nullptr, 0, "CMathCounter", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CMathCounter>(CMathCounter*) {
    typedef CMathCounter classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHitMax", 0x449, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHitMin", 0x448, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMin", 0x440, 1, DataDescFlags(6), "min", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMax", 0x444, 1, DataDescFlags(6), "max", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDisabled", 0x44a, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputAdd", 0, 1, 8, "Add", nullptr, static_cast<inputfunc_t>(&CMathCounter::InputAdd), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputDivide", 0, 1, 8, "Divide", nullptr, static_cast<inputfunc_t>(&CMathCounter::InputDivide), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputMultiply", 0, 1, 8, "Multiply", nullptr, static_cast<inputfunc_t>(&CMathCounter::InputMultiply), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetValue", 0, 1, 8, "SetValue", nullptr, static_cast<inputfunc_t>(&CMathCounter::InputSetValue), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetValueNoFire", 0, 1, 8, "SetValueNoFire", nullptr, static_cast<inputfunc_t>(&CMathCounter::InputSetValueNoFire), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSubtract", 0, 1, 8, "Subtract", nullptr, static_cast<inputfunc_t>(&CMathCounter::InputSubtract), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetHitMax", 0, 1, 8, "SetHitMax", nullptr, static_cast<inputfunc_t>(&CMathCounter::InputSetHitMax), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetHitMin", 0, 1, 8, "SetHitMin", nullptr, static_cast<inputfunc_t>(&CMathCounter::InputSetHitMin), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputGetValue", 0, 1, 8, "GetValue", nullptr, static_cast<inputfunc_t>(&CMathCounter::InputGetValue), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CMathCounter::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CMathCounter::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OutValue", 0x450, 1, DataDescFlags(0x16), "OutValue", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnHitMin", 0x4a0, 1, DataDescFlags(0x16), "OnHitMin", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnHitMax", 0x4c8, 1, DataDescFlags(0x16), "OnHitMax", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnChangedFromMin", 0x4f0, 1, DataDescFlags(0x16), "OnChangedFromMin", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnChangedFromMax", 0x518, 1, DataDescFlags(0x16), "OnChangedFromMax", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnGetValue", 0x478, 1, DataDescFlags(0x16), "OnGetValue", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "startvalue", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
