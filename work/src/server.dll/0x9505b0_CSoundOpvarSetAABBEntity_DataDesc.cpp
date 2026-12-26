// src: str "CSoundOpvarSetAABBEntity" (datamap_t class name), str member / map names below; FUN_9505b0
// server.dll 0x9505b0 (1327 B): data-description initializer of CSoundOpvarSetAABBEntity (base map CSoundOpvarSetPointEntity at 0x11da680).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 10 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CSoundOpvarSetPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CSoundOpvarSetAABBEntity : public CSoundOpvarSetPointEntity {
public:
    static datamap_t m_DataMap;
    void SetOpvarThink(); // src: server.dll:0x90a100 (function-table entry; guess: no-argument think signature)
};

datamap_t CSoundOpvarSetAABBEntity::m_DataMap = { nullptr, 0, "CSoundOpvarSetAABBEntity", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CSoundOpvarSetAABBEntity>(CSoundOpvarSetAABBEntity*) {
    typedef CSoundOpvarSetAABBEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CSoundOpvarSetPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CSoundOpvarSetAABBEntity", "SetOpvarThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CSoundOpvarSetAABBEntity::SetOpvarThink)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vDistanceInnerMins", 0x530, 1, DataDescFlags(6), "box_inner_mins", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vDistanceInnerMaxs", 0x53c, 1, DataDescFlags(6), "box_inner_maxs", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vDistanceOuterMins", 0x548, 1, DataDescFlags(6), "box_outer_mins", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vDistanceOuterMaxs", 0x554, 1, DataDescFlags(6), "box_outer_maxs", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nAABBDirection", 0x560, 1, DataDescFlags(6), "AABBDirection", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vInnerMins", 0x564, 1, DataDescFlags(6), "Inner mins", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vInnerMaxs", 0x570, 1, DataDescFlags(6), "Inner maxs", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vOuterMins", 0x57c, 1, DataDescFlags(6), "Outer mins", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vOuterMaxs", 0x588, 1, DataDescFlags(6), "Outer maxs", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
