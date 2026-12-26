// src: str "CTriggerDetectExplosion" (datamap_t class name); static image of the entry (member name, offset, type) and the values stored at run time.
// server.dll:0x0865d0 (216 B): data-description initializer of CTriggerDetectExplosion (base map CBaseTrigger), one entry.
// guess: the Source BEGIN_DATADESC_GUTS shape and name of the function. Area game; profile valve, 14.29.30148, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* eventFuncs; // server.dll:0x11171d0 (public Source SDK saverestoretypes.h: operations of DEFINE_OUTPUT)

class CBaseTrigger : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CTriggerDetectExplosion : public CBaseTrigger {
public:
    static datamap_t m_DataMap;
};

datamap_t CTriggerDetectExplosion::m_DataMap = { nullptr, 0, "CTriggerDetectExplosion", nullptr };

template <typename T> void DataMapInit(T*);

template <> void DataMapInit<CTriggerDetectExplosion>(CTriggerDetectExplosion*) {
    typedef CTriggerDetectExplosion classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseTrigger::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDetectedExplosion", 0x818, 1, DataDescFlags(0x16), "OnDetectedExplosion", eventFuncs, nullptr, nullptr, DataDescFieldSize(0x28), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
