// src: str "CSoundEnt" (datamap_t class name), str member / map names below; FUN_082a80
// server.dll 0x082a80 (505 B): data-description initializer of CSoundEnt (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CSound { // src: str "CSound" (its datamap_t class name); embedded field type, only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CPointEntity { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CSoundEnt : public CPointEntity {
public:
    static datamap_t m_DataMap;
};

datamap_t CSoundEnt::m_DataMap = { nullptr, 0, "CSoundEnt", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CSoundEnt>(CSoundEnt*) {
    typedef CSoundEnt classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iFreeSound", 0x440, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iActiveSound", 0x444, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_cLastActiveSounds", 0x448, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_SoundPool", 0x44c, 128, 2, nullptr, nullptr, nullptr, &CSound::m_DataMap, DataDescFieldSize(52), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
