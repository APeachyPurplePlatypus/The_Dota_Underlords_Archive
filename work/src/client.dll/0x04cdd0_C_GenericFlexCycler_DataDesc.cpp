// src: str "C_GenericFlexCycler" (datamap_t class name), str member / map names below; FUN_04cdd0
// client.dll 0x04cdd0 (527 B): data-description initializer of C_GenericFlexCycler (base map C_FlexCycler at 0x1096e70).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_FlexCycler : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_GenericFlexCycler : public C_FlexCycler {
public:
    static datamap_t m_DataMap;
};

datamap_t C_GenericFlexCycler::m_DataMap = { nullptr, 0, "C_GenericFlexCycler", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<C_GenericFlexCycler>(C_GenericFlexCycler*) {
    typedef C_GenericFlexCycler classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_FlexCycler::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nTestMode", 0x2a98, 1, 4, "testMode", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_poseParameterName", 0x2aa0, 1, 4, "poseParameterName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDoClientSideAnimation", 0x2aa8, 1, 4, "doClientSideAnimation", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_layerSequence", 0x2ab0, 2, 0x10004, "layerSequence%d", nullptr, nullptr, nullptr, DataDescFieldSize(16), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
