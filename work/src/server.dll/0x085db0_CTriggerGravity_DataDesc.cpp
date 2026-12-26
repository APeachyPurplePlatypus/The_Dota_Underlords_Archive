// src: str "CTriggerGravity" (datamap_t class name); static image of the entry (member name, offset, type) and the values stored at run time.
// server.dll:0x085db0 (259 B): data-description initializer of CTriggerGravity (base map CBaseTrigger), one entry.
// guess: the Source BEGIN_DATADESC_GUTS shape and name of the function. Area game; profile valve, 14.29.30148, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/w160_datadesc.h"

// server.dll:0xbff0e0: joins the class and the function name into a pooled string. guess: name
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);

typedef void (CBaseEntity::*BASEPTR)(); // public Source SDK baseentity.h

class CBaseTrigger : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CTriggerGravity : public CBaseTrigger {
public:
    static datamap_t m_DataMap;
    void GravityTouch(); // server.dll:0x97cf20; its parameter is not needed here
};

datamap_t CTriggerGravity::m_DataMap = { nullptr, 0, "CTriggerGravity", nullptr };

template <typename T> void DataMapInit(T*);

template <> void DataMapInit<CTriggerGravity>(CTriggerGravity*) {
    typedef CTriggerGravity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseTrigger::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { FIELD_VOID, AllocateDataDescName("CTriggerGravity", "GravityTouch"), 0, 1, 0x20, nullptr, nullptr,
          reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CTriggerGravity::GravityTouch)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
