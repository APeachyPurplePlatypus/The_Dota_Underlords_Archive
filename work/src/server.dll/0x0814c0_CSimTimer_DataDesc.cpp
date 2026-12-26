// src: str "CSimTimer" (datamap_t class name), str member / map names below; FUN_0814c0
// server.dll 0x0814c0 (160 B): data-description initializer of CSimTimer (base map CSimpleSimTimer at 0x11d62f8).
// Same table in client.dll 0x055290 (shared code; that row is bound to this source).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 1 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


class CSimpleSimTimer {
public:
    static datamap_t m_DataMap;
};

class CSimTimer : public CSimpleSimTimer {
public:
    static datamap_t m_DataMap;
};

datamap_t CSimTimer::m_DataMap = { nullptr, 0, "CSimTimer", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CSimTimer>(CSimTimer*) {
    typedef CSimTimer classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CSimpleSimTimer::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_interval", 4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
