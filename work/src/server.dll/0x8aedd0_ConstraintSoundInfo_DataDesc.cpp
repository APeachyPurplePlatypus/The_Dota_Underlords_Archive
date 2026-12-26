// src: str "ConstraintSoundInfo" (datamap_t class name), str member / map names below; FUN_8aedd0
// server.dll 0x8aedd0 (696 B): data-description initializer of ConstraintSoundInfo (no base map).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


class SimpleConstraintSoundProfile { // src: str "SimpleConstraintSoundProfile" (class name of the embedded datamap_t at server.dll:0x11bf950)
public:
    static datamap_t m_DataMap;
};
class ConstraintSoundInfo {
public:
    static datamap_t m_DataMap;
};

datamap_t ConstraintSoundInfo::m_DataMap = { nullptr, 0, "ConstraintSoundInfo", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<ConstraintSoundInfo>(ConstraintSoundInfo*) {
    typedef ConstraintSoundInfo classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_soundProfile", 0x20, 1, 2, "", nullptr, nullptr, &SimpleConstraintSoundProfile::m_DataMap, 32, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszTravelSoundFwd", 0x50, 1, DataDescFlags(6), "slidesoundfwd", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszTravelSoundBack", 0x58, 1, DataDescFlags(6), "slidesoundback", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszReversalSounds[0]", 0x68, 1, DataDescFlags(6), "reversalsoundSmall", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszReversalSounds[1]", 0x70, 1, DataDescFlags(6), "reversalsoundMedium", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszReversalSounds[2]", 0x78, 1, DataDescFlags(6), "reversalsoundLarge", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
