// src: str "CBaseVRHandAttachment" (datamap_t class name), str member / map names below; FUN_065a80
// server.dll 0x065a80 (521 B): data-description initializer of CBaseVRHandAttachment (base map CBaseAnimating at 0x117cb68).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CBaseAnimating { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CBaseVRHandAttachment : public CBaseAnimating {
public:
    static datamap_t m_DataMap;
};

datamap_t CBaseVRHandAttachment::m_DataMap = { nullptr, 0, "CBaseVRHandAttachment", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CBaseVRHandAttachment>(CBaseVRHandAttachment*) {
    typedef CBaseVRHandAttachment classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseAnimating::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hAttachedHand", 0x7f0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIsAttached", 0x7f4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnAttachedToHand", 0x7a0, 1, DataDescFlags(0x16), "OnAttachedToHand", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDetachedFromHand", 0x7c8, 1, DataDescFlags(0x16), "OnDetachedFromHand", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
