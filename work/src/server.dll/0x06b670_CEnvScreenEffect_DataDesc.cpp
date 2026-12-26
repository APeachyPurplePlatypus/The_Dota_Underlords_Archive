// src: str "CEnvScreenEffect" (datamap_t class name), str member / map names below; FUN_06b670
// server.dll 0x06b670 (529 B): data-description initializer of CEnvScreenEffect (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// The +0x38 slot holds enum type names here, so this table uses the w170 header (untyped +0x38).
#include "include/w170_datadesc.h"

class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvScreenEffect : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputStartEffect(inputdata_t& inputdata); // src: server.dll:0x828ac0
    void InputStopEffect(inputdata_t& inputdata); // src: server.dll:0x828b40
};

datamap_t CEnvScreenEffect::m_DataMap = { nullptr, 0, "CEnvScreenEffect", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CEnvScreenEffect>(CEnvScreenEffect*) {
    typedef CEnvScreenEffect classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDuration", 0x440, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nType", 0x444, 1, DataDescFlags(0x100006), "type", nullptr, nullptr, "ScreenEffectType_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputStartEffect", 0, 1, 8, "StartEffect", nullptr, static_cast<inputfunc_t>(&CEnvScreenEffect::InputStartEffect), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputStopEffect", 0, 1, 8, "StopEffect", nullptr, static_cast<inputfunc_t>(&CEnvScreenEffect::InputStopEffect), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
