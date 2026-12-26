// src: str "C_BaseVRHandAttachment" (datamap_t class name), str member / map names below; FUN_7a3a70
// client.dll 0x7a3a70 (748 B): data-description initializer of C_BaseVRHandAttachment (base map C_BaseAnimating at 0x107d208).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_102d250; // src: client.dll:0x102d250

class C_BaseAnimating : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_BaseVRHandAttachment : public C_BaseAnimating {
public:
    static datamap_t m_DataMap;
};

datamap_t C_BaseVRHandAttachment::m_DataMap = { nullptr, 0, "C_BaseVRHandAttachment", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_BaseVRHandAttachment>(C_BaseVRHandAttachment*) {
    typedef C_BaseVRHandAttachment classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseAnimating::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hAttachedHand", 0x8f8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIsAttached", 0x8fc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnAttachedToHand", 0x8a8, 1, DataDescFlags(0x16), "OnAttachedToHand", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDetachedFromHand", 0x8d0, 1, DataDescFlags(0x16), "OnDetachedFromHand", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hOldAttachedHand", 0x898, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(41), "m_hMaterialOverride", 0x8a0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
