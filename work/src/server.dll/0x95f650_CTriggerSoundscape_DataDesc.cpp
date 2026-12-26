// src: str "CTriggerSoundscape" (datamap_t class name), str member / map names below; FUN_95f650
// server.dll 0x95f650 (686 B): data-description initializer of CTriggerSoundscape (base map CBaseTrigger at 0x11e1430).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

#include "include/w170_utlvector_dataops.h"
class CBasePlayer; // src: RTTI of a CUtlVectorDataOps instantiation below
// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CBaseTrigger : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CTriggerSoundscape : public CBaseTrigger {
public:
    static datamap_t m_DataMap;
    void PlayerUpdateThink(); // src: server.dll:0x95fc40 (function-table entry; guess: no-argument think signature)
};

datamap_t CTriggerSoundscape::m_DataMap = { nullptr, 0, "CTriggerSoundscape", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CTriggerSoundscape>(CTriggerSoundscape*) {
    typedef CTriggerSoundscape classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseTrigger::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CTriggerSoundscape", "PlayerUpdateThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CTriggerSoundscape::PlayerUpdateThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_SoundscapeName", 0x7e8, 1, DataDescFlags(6), "soundscape", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hSoundscape", 0x7e0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_spectators", 0x7f0, 1, 2, nullptr, CUtlVectorDataopsInstantiator<13>::GetDataOps(static_cast<CUtlVector<CHandle<CBasePlayer>, CUtlMemory<CHandle<CBasePlayer>, int>>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
