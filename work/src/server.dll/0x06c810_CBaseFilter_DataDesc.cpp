// src: str "CBaseFilter" (datamap_t class name), str member / map names below; FUN_06c810
// server.dll 0x06c810 (579 B): data-description initializer of CBaseFilter (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CBaseFilter : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputTestActivator(inputdata_t& inputdata); // src: server.dll:0x837ac0
};

datamap_t CBaseFilter::m_DataMap = { nullptr, 0, "CBaseFilter", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CBaseFilter>(CBaseFilter*) {
    typedef CBaseFilter classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNegated", 0x440, 1, DataDescFlags(6), "Negated", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTestActivator", 0, 1, 8, "TestActivator", nullptr, static_cast<inputfunc_t>(&CBaseFilter::InputTestActivator), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPass", 0x448, 1, DataDescFlags(0x16), "OnPass", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnFail", 0x470, 1, DataDescFlags(0x16), "OnFail", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
