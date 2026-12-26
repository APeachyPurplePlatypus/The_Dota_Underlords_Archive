// src: str "CPhysMagnet" (datamap_t class name), str member / map names below; FUN_8d5110
// server.dll 0x8d5110 (1920 B): data-description initializer of CPhysMagnet (base map CBaseAnimating at 0x117cb68).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 15 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

#include "include/w170_utlvector_dataops.h"
struct magnetted_objects_t; // src: RTTI of a CUtlVectorDataOps instantiation below

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CBaseAnimating : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPhysMagnet : public CBaseAnimating {
public:
    static datamap_t m_DataMap;
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x8d6b00
    void InputTurnOn(inputdata_t& inputdata); // src: server.dll:0x8d6ae0
    void InputTurnOff(inputdata_t& inputdata); // src: server.dll:0x8d6af0
};

datamap_t CPhysMagnet::m_DataMap = { nullptr, 0, "CPhysMagnet", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPhysMagnet>(CPhysMagnet*) {
    typedef CPhysMagnet classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseAnimating::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnMagnetAttach", 0x7a0, 1, DataDescFlags(0x16), "OnAttach", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnMagnetDetach", 0x7c8, 1, DataDescFlags(0x16), "OnDetach", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_massScale", 0x7f0, 1, DataDescFlags(6), "massScale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iMaxObjectsAttached", 0x828, 1, DataDescFlags(6), "maxobjects", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_forceLimit", 0x7f4, 1, DataDescFlags(6), "forcelimit", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_torqueLimit", 0x7f8, 1, DataDescFlags(6), "torquelimit", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_MagnettedEntities", 0x800, 1, 2, nullptr, CUtlVectorDataopsInstantiator<10>::GetDataOps(static_cast<CUtlVector<magnetted_objects_t, CUtlMemory<magnetted_objects_t, int>>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bActive", 0x818, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHasHitSomething", 0x819, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTotalMass", 0x81c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flRadius", 0x820, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flNextSuckTime", 0x824, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CPhysMagnet::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&CPhysMagnet::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&CPhysMagnet::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
