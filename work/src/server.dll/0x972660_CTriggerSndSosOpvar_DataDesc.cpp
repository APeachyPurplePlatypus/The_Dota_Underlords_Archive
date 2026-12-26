// src: str "CTriggerSndSosOpvar" (datamap_t class name), str member / map names below; FUN_972660
// server.dll 0x972660 (1898 B): data-description initializer of CTriggerSndSosOpvar (base map CBaseTrigger at 0x11e1430).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 16 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CBaseTrigger : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CTriggerSndSosOpvar : public CBaseTrigger {
public:
    static datamap_t m_DataMap;
    void SndSosTriggerOpvarWaitOver(); // src: server.dll:0x835590 (function-table entry; guess: no-argument think signature)
};

datamap_t CTriggerSndSosOpvar::m_DataMap = { nullptr, 0, "CTriggerSndSosOpvar", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CTriggerSndSosOpvar>(CTriggerSndSosOpvar*) {
    typedef CTriggerSndSosOpvar classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseTrigger::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flWait", 0x810, 1, DataDescFlags(6), "wait", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flCenterSize", 0x804, 1, DataDescFlags(6), "centersize", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMinVal", 0x808, 1, DataDescFlags(6), "minimum_value", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxVal", 0x80c, 1, DataDescFlags(6), "maximum_value", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_stackName", 0x820, 1, DataDescFlags(6), "stackname", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_operatorName", 0x828, 1, DataDescFlags(6), "operatorname", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_opvarName", 0x818, 1, DataDescFlags(6), "opvarname", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bVolIs2D", 0x830, 1, DataDescFlags(6), "is2d", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CTriggerSndSosOpvar", "SndSosTriggerOpvarWaitOver"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CTriggerSndSosOpvar::SndSosTriggerOpvarWaitOver)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_hTouchingPlayers", 0x7e0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_flPosition", 0x7f8, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_opvarNameChar", 0x831, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_stackNameChar", 0x931, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_operatorNameChar", 0xa31, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_VecNormPos", 0xb34, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_flNormCenterSize", 0xb40, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
