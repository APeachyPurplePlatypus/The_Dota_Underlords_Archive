// src: str "CPhysFixed" (datamap_t class name), str member / map names below; FUN_8aa710
// server.dll 0x8aa710 (1274 B): data-description initializer of CPhysFixed (base map CPhysConstraint at 0x11bb478).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 10 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPhysConstraint : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPhysFixed : public CPhysConstraint {
public:
    static datamap_t m_DataMap;
    void InputSetLinearFrequency(inputdata_t& inputdata); // src: server.dll:0x8ab030
    void InputSetLinearDampingRatio(inputdata_t& inputdata); // src: server.dll:0x8ab090
    void InputSetAngularFrequency(inputdata_t& inputdata); // src: server.dll:0x8ab0f0
    void InputSetAngularDampingRatio(inputdata_t& inputdata); // src: server.dll:0x8ab150
};

datamap_t CPhysFixed::m_DataMap = { nullptr, 0, "CPhysFixed", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPhysFixed>(CPhysFixed*) {
    typedef CPhysFixed classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPhysConstraint::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLinearFrequency", 0x498, 1, DataDescFlags(6), "linearfrequency", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLinearDampingRatio", 0x49c, 1, DataDescFlags(6), "lineardampingratio", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAngularFrequency", 0x4a0, 1, DataDescFlags(6), "angularfrequency", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAngularDampingRatio", 0x4a4, 1, DataDescFlags(6), "angulardampingratio", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnableLinearConstraint", 0x4a8, 1, DataDescFlags(6), "enablelinearconstraint", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnableAngularConstraint", 0x4a9, 1, DataDescFlags(6), "enableangularconstraint", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetLinearFrequency", 0, 1, 8, "SetLinearFrequency", nullptr, static_cast<inputfunc_t>(&CPhysFixed::InputSetLinearFrequency), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetLinearDampingRatio", 0, 1, 8, "SetLinearDampingRatio", nullptr, static_cast<inputfunc_t>(&CPhysFixed::InputSetLinearDampingRatio), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetAngularFrequency", 0, 1, 8, "SetAngularFrequency", nullptr, static_cast<inputfunc_t>(&CPhysFixed::InputSetAngularFrequency), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetAngularDampingRatio", 0, 1, 8, "SetAngularDampingRatio", nullptr, static_cast<inputfunc_t>(&CPhysFixed::InputSetAngularDampingRatio), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
