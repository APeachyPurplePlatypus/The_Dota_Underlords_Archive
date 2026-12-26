// src: str "CEnvSoundscape" (datamap_t class name), str member / map names below; FUN_95d970
// server.dll 0x95d970 (1371 B): data-description initializer of CEnvSoundscape (base map CServerOnlyEntity at 0x118d318).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 11 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CServerOnlyEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvSoundscape : public CServerOnlyEntity {
public:
    static datamap_t m_DataMap;
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x95df50
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x95df90
    void InputToggleEnabled(inputdata_t& inputdata); // src: server.dll:0x95dfd0
};

datamap_t CEnvSoundscape::m_DataMap = { nullptr, 0, "CEnvSoundscape", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvSoundscape>(CEnvSoundscape*) {
    typedef CEnvSoundscape classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CServerOnlyEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flRadius", 0x468, 1, DataDescFlags(6), "radius", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_soundscapeIndex", 0x478, 1, DataDescFlags(0), nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_soundscapeEntityListId", 0x47c, 1, DataDescFlags(0), nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_soundscapeName", 0x470, 1, DataDescFlags(6), "soundscape", nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hProxySoundscape", 0x4c0, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_positionNames", 0x480, 8, DataDescFlags(0x8006), "position%d", nullptr, nullptr, nullptr, 64, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDisabled", 0x4c4, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, DataDescFlags(8), "Enable", nullptr, static_cast<inputfunc_t>(&CEnvSoundscape::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, DataDescFlags(8), "Disable", nullptr, static_cast<inputfunc_t>(&CEnvSoundscape::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggleEnabled", 0, 1, DataDescFlags(8), "ToggleEnabled", nullptr, static_cast<inputfunc_t>(&CEnvSoundscape::InputToggleEnabled), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPlay", 0x440, 1, DataDescFlags(0x16), "OnPlay", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
