// src: str "CAISound" (datamap_t class name), str member / map names below; FUN_955e70
// server.dll 0x955e70 (1151 B): data-description initializer of CAISound (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 9 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CAISound : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputInsertSound(inputdata_t& inputdata); // src: server.dll:0x9562f0
    void InputEmitAISound(inputdata_t& inputdata); // src: server.dll:0x956460
    void InputStopAISound(inputdata_t& inputdata); // src: server.dll:0x9566f0
};

datamap_t CAISound::m_DataMap = { nullptr, 0, "CAISound", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CAISound>(CAISound*) {
    typedef CAISound classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iSoundType", 0x440, 1, DataDescFlags(6), "soundtype", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iSoundContext", 0x444, 1, DataDescFlags(6), "soundcontext", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iVolume", 0x448, 1, DataDescFlags(6), "volume", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDuration", 0x450, 1, DataDescFlags(6), "duration", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszProxyEntityName", 0x458, 1, DataDescFlags(6), "locationproxy", nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iSoundIndex", 0x44c, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputInsertSound", 0, 1, DataDescFlags(8), "InsertSound", nullptr, static_cast<inputfunc_t>(&CAISound::InputInsertSound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEmitAISound", 0, 1, DataDescFlags(8), "EmitAISound", nullptr, static_cast<inputfunc_t>(&CAISound::InputEmitAISound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopAISound", 0, 1, DataDescFlags(8), "StopAISound", nullptr, static_cast<inputfunc_t>(&CAISound::InputStopAISound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
