// src: str "CTriggerDetectBulletFire" (datamap_t class name), str member / map names below; FUN_086480
// server.dll 0x086480 (336 B): data-description initializer of CTriggerDetectBulletFire (base map CBaseTrigger at 0x11e1430).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 2 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CBaseTrigger { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CTriggerDetectBulletFire : public CBaseTrigger {
public:
    static datamap_t m_DataMap;
};

datamap_t CTriggerDetectBulletFire::m_DataMap = { nullptr, 0, "CTriggerDetectBulletFire", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CTriggerDetectBulletFire>(CTriggerDetectBulletFire*) {
    typedef CTriggerDetectBulletFire classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseTrigger::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bPlayerFireOnly", 0x7e0, 1, DataDescFlags(6), "player_fire_only", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDetectedBulletFire", 0x7e8, 1, DataDescFlags(0x16), "OnDetectedBulletFire", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
