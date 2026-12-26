// src: str "CChangeLevel" (datamap_t class name), str member / map names below; FUN_976740
// server.dll 0x976740 (1062 B): data-description initializer of CChangeLevel (base map CBaseTrigger at 0x11e1430).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 9 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CBaseTrigger : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CChangeLevel : public CBaseTrigger {
public:
    static datamap_t m_DataMap;
    void InputChangeLevel(inputdata_t& inputdata); // src: server.dll:0x977e60
};

datamap_t CChangeLevel::m_DataMap = { nullptr, 0, "CChangeLevel", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CChangeLevel>(CChangeLevel*) {
    typedef CChangeLevel classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseTrigger::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "m_sMapName", 0x7e0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "m_sLandmarkName", 0x7e8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bTouched", 0x818, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNoTouch", 0x819, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNewChapter", 0x81a, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputChangeLevel", 0, 1, 8, "ChangeLevel", nullptr, static_cast<inputfunc_t>(&CChangeLevel::InputChangeLevel), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnChangeLevel", 0x7f0, 1, DataDescFlags(0x16), "OnChangeLevel", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "map", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "landmark", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
