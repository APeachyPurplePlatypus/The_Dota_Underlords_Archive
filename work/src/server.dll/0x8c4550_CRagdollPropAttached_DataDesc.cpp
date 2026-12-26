// src: str "CRagdollPropAttached" (datamap_t class name), str member / map names below; FUN_8c4550
// server.dll 0x8c4550 (714 B): data-description initializer of CRagdollPropAttached (base map CRagdollProp at 0x11bf8e0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CRagdollProp : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CRagdollPropAttached : public CRagdollProp {
public:
    static datamap_t m_DataMap;
};

datamap_t CRagdollPropAttached::m_DataMap = { nullptr, 0, "CRagdollPropAttached", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CRagdollPropAttached>(CRagdollPropAttached*) {
    typedef CRagdollPropAttached classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CRagdollProp::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_boneIndexAttached", 0x960, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_ragdollAttachedObjectIndex", 0x964, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_attachmentPointBoneSpace", 0x968, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_attachmentPointRagdollSpace", 0x974, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bShouldDetach", 0x980, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bShouldDeleteAttachedActivationRecord", 0x990, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
