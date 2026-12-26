// src: str "CStopwatch" (datamap_t class name), str member / map names below; FUN_081720
// server.dll 0x081720 (160 B): data-description initializer of CStopwatch (base map CStopwatchBase at 0x11d6250).
// Same table in client.dll 0x0554f0 (shared code; that row is bound to this source).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 1 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


class CStopwatchBase { // bases not declared
public:
    static datamap_t m_DataMap;
};

class CStopwatch : public CStopwatchBase {
public:
    static datamap_t m_DataMap;
};

datamap_t CStopwatch::m_DataMap = { nullptr, 0, "CStopwatch", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CStopwatch>(CStopwatch*) {
    typedef CStopwatch classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CStopwatchBase::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_interval", 0x10, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
