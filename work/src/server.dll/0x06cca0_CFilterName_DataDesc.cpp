// src: str "CFilterName" (datamap_t class name); static image of the entry (member name, offset, type) and the values stored at run time.
// server.dll:0x06cca0 (205 B): data-description initializer of CFilterName (base map CBaseFilter), one entry.
// guess: the Source BEGIN_DATADESC_GUTS shape and name of the function. Area game; profile valve, 14.29.30148, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/w160_datadesc.h"

class CBaseFilter : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CFilterName : public CBaseFilter {
public:
    static datamap_t m_DataMap;
};

datamap_t CFilterName::m_DataMap = { nullptr, 0, "CFilterName", nullptr };

template <typename T> void DataMapInit(T*);

template <> void DataMapInit<CFilterName>(CFilterName*) {
    typedef CFilterName classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseFilter::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iFilterName", 0x498, 1, DataDescFlags(6), "filtername", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
