// src: str "C_PropHMDAvatar" (datamap_t class name), str member / map names below; FUN_8869a0
// client.dll 0x8869a0 (712 B): data-description initializer of C_PropHMDAvatar (base map C_PropVRTrackedObject at 0x109c590).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_PropVRTrackedObject : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_PropHMDAvatar : public C_PropVRTrackedObject {
public:
    static datamap_t m_DataMap;
};

datamap_t C_PropHMDAvatar::m_DataMap = { nullptr, 0, "C_PropHMDAvatar", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_PropHMDAvatar>(C_PropHMDAvatar*) {
    typedef C_PropHMDAvatar classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_PropVRTrackedObject::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hCloseCaption", 0x9b0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hVRControllers", 0x9a0, 4, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(16), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_hLiteralControllerSlots", 0x990, 2, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_hLogicalControllerSlots", 0x998, 2, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bLocalHMDPoseValid", 0x9b4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLastZPos", 0x9b8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
