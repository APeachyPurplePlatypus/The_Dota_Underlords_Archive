// src: str "CSoundEventEntity" (datamap_t class name), str member / map names below; FUN_95a5b0
// server.dll 0x95a5b0 (1727 B): data-description initializer of CSoundEventEntity (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 20 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CSoundEventEntity : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputSetSoundName(inputdata_t& inputdata); // src: server.dll:0x95b1b0
    void InputSetSourceEntity(inputdata_t& inputdata); // src: server.dll:0x95b230
    void InputStartSound(inputdata_t& inputdata); // src: server.dll:0x7b5410
    void InputPauseSound(inputdata_t& inputdata); // src: server.dll:0x95b350
    void InputUnPauseSound(inputdata_t& inputdata); // src: server.dll:0x95b450
    void InputStopSound(inputdata_t& inputdata); // src: server.dll:0x95b470
    void SoundFinishedThink(); // src: server.dll:0x95c080 (function-table entry; guess: no-argument think signature)
};

datamap_t CSoundEventEntity::m_DataMap = { nullptr, 0, "CSoundEventEntity", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CSoundEventEntity>(CSoundEventEntity*) {
    typedef CSoundEventEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetSoundName", 0, 1, 8, "SetSoundEventName", nullptr, static_cast<inputfunc_t>(&CSoundEventEntity::InputSetSoundName), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetSourceEntity", 0, 1, 8, "SetSourceEntity", nullptr, static_cast<inputfunc_t>(&CSoundEventEntity::InputSetSourceEntity), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputStartSound", 0, 1, 8, "StartSound", nullptr, static_cast<inputfunc_t>(&CSoundEventEntity::InputStartSound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputPauseSound", 0, 1, 8, "PauseSound", nullptr, static_cast<inputfunc_t>(&CSoundEventEntity::InputPauseSound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputUnPauseSound", 0, 1, 8, "UnPauseSound", nullptr, static_cast<inputfunc_t>(&CSoundEventEntity::InputUnPauseSound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopSound", 0, 1, 8, "StopSound", nullptr, static_cast<inputfunc_t>(&CSoundEventEntity::InputStopSound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartOnSpawn", 0x440, 1, DataDescFlags(6), "startOnSpawn", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bToLocalPlayer", 0x441, 1, DataDescFlags(6), "toLocalPlayer", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStopOnNew", 0x442, 1, DataDescFlags(6), "stopOnNew", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bSaveRestore", 0x443, 1, DataDescFlags(6), "saveAndRestore", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bSavedIsPlaying", 0x444, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flSavedElapsedTime", 0x448, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszSoundName", 0x450, 1, DataDescFlags(6), "soundName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszSourceEntityName", 0x458, 1, DataDescFlags(6), "sourceEntityName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszAttachmentName", 0x460, 1, DataDescFlags(6), "sourceEntityAttachment", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nGUID", 0x4e0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hSource", 0x4e8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CSoundEventEntity", "SoundFinishedThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CSoundEventEntity::SoundFinishedThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_onGUIDChanged", 0x468, 1, DataDescFlags(0x16), "SoundEventGuid", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_onSoundFinished", 0x490, 1, DataDescFlags(0x16), "OnSoundFinished", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
