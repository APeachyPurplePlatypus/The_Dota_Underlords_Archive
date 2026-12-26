// src: str "C_PathParticleRope" (datamap_t class name), str member / map names below; FUN_73ff60
// client.dll 0x73ff60 (3352 B): data-description initializer of C_PathParticleRope (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 24 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"
#include "include/w183_saverestore_utlvector.h"

// src: RTTI .?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@MVNetworkVar_m_PathNodes_RadiusScale@C_PathParticleRope@@$0?0@@$00@@
// src: RTTI .?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@VVector@@VNetworkVar_m_PathNodes_Color@C_PathParticleRope@@$0?0@@$02@@
// src: RTTI .?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@VVector@@VNetworkVar_m_PathNodes_Position@C_PathParticleRope@@$0?0@@$02@@
// src: RTTI .?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@VVector@@VNetworkVar_m_PathNodes_TangentIn@C_PathParticleRope@@$0?0@@$02@@
// src: RTTI .?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@VVector@@VNetworkVar_m_PathNodes_TangentOut@C_PathParticleRope@@$0?0@@$02@@
// src: RTTI .?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@_NVNetworkVar_m_PathNodes_PinEnabled@C_PathParticleRope@@$0?0@@$05@@
template <class Type, class Changer, int nIndex> class CNetworkUtlVectorBase;
class Vector;
class CUtlSymbolLarge; // src: RTTI .?AV?$CUtlVectorDataOps@V?$CUtlVector@VCUtlSymbolLarge@@V?$CUtlMemory@VCUtlSymbolLarge@@H@@@@$01@@

class C_PathParticleRope : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
    class NetworkVar_m_PathNodes_Color; // src: RTTI (CNetworkUtlVector member changer)
    class NetworkVar_m_PathNodes_PinEnabled; // src: RTTI (CNetworkUtlVector member changer)
    class NetworkVar_m_PathNodes_Position; // src: RTTI (CNetworkUtlVector member changer)
    class NetworkVar_m_PathNodes_RadiusScale; // src: RTTI (CNetworkUtlVector member changer)
    class NetworkVar_m_PathNodes_TangentIn; // src: RTTI (CNetworkUtlVector member changer)
    class NetworkVar_m_PathNodes_TangentOut; // src: RTTI (CNetworkUtlVector member changer)
    void InputStart(inputdata_t& inputdata); // src: client.dll:0x742470
    void InputStop(inputdata_t& inputdata); // src: client.dll:0x742520
    void InputStopEndCap(inputdata_t& inputdata); // src: client.dll:0x742560
    void InputDestroy(inputdata_t& inputdata); // src: client.dll:0x7425a0
    void InputDisablePin(inputdata_t& inputdata); // src: client.dll:0x7425e0
    void InputSetRadius(inputdata_t& inputdata); // src: client.dll:0x742650
    void InputSetSlack(inputdata_t& inputdata); // src: client.dll:0x7426c0
};

datamap_t C_PathParticleRope::m_DataMap = { nullptr, 0, "C_PathParticleRope", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_PathParticleRope>(C_PathParticleRope*) {
    typedef C_PathParticleRope classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartActive", 0x4d8, 1, DataDescFlags(6), "start_active", nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxSimulationTime", 0x4dc, 1, DataDescFlags(6), "max_simulation_time", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszEffectName", 0x4e0, 1, DataDescFlags(6), "effect_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flParticleSpacing", 0x500, 1, DataDescFlags(6), "particle_spacing", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flSlack", 0x504, 1, DataDescFlags(6), "slack", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flRadius", 0x508, 1, DataDescFlags(6), "radius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_ColorTint", 0x50c, 1, DataDescFlags(6), "color_tint", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "pathNodes", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_iEffectIndex", 0x518, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nEffectState", 0x510, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_Name", 0x4e8, 1, 2, nullptr, UTLVECTOR_DATAOPS(2, CUtlVector<CUtlSymbolLarge>), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_Position", 0x520, 1, 2, nullptr, CUtlVectorDataopsInstantiator<3>::GetDataOps(static_cast<CNetworkUtlVectorBase<Vector, C_PathParticleRope::NetworkVar_m_PathNodes_Position, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_TangentIn", 0x538, 1, 2, nullptr, CUtlVectorDataopsInstantiator<3>::GetDataOps(static_cast<CNetworkUtlVectorBase<Vector, C_PathParticleRope::NetworkVar_m_PathNodes_TangentIn, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_TangentOut", 0x550, 1, 2, nullptr, CUtlVectorDataopsInstantiator<3>::GetDataOps(static_cast<CNetworkUtlVectorBase<Vector, C_PathParticleRope::NetworkVar_m_PathNodes_TangentOut, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_Color", 0x568, 1, 2, nullptr, CUtlVectorDataopsInstantiator<3>::GetDataOps(static_cast<CNetworkUtlVectorBase<Vector, C_PathParticleRope::NetworkVar_m_PathNodes_Color, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_PinEnabled", 0x580, 1, 2, nullptr, CUtlVectorDataopsInstantiator<6>::GetDataOps(static_cast<CNetworkUtlVectorBase<bool, C_PathParticleRope::NetworkVar_m_PathNodes_PinEnabled, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_RadiusScale", 0x598, 1, 2, nullptr, CUtlVectorDataopsInstantiator<1>::GetDataOps(static_cast<CNetworkUtlVectorBase<float, C_PathParticleRope::NetworkVar_m_PathNodes_RadiusScale, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStart", 0, 1, 8, "Start", nullptr, static_cast<inputfunc_t>(&C_PathParticleRope::InputStart), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStop", 0, 1, 8, "Stop", nullptr, static_cast<inputfunc_t>(&C_PathParticleRope::InputStop), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopEndCap", 0, 1, 8, "StopPlayEndCap", nullptr, static_cast<inputfunc_t>(&C_PathParticleRope::InputStopEndCap), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDestroy", 0, 1, 8, "DestroyImmediately", nullptr, static_cast<inputfunc_t>(&C_PathParticleRope::InputDestroy), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputDisablePin", 0, 1, 8, "DisablePin", nullptr, static_cast<inputfunc_t>(&C_PathParticleRope::InputDisablePin), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetRadius", 0, 1, 8, "SetRadius", nullptr, static_cast<inputfunc_t>(&C_PathParticleRope::InputSetRadius), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetSlack", 0, 1, 8, "SetSlack", nullptr, static_cast<inputfunc_t>(&C_PathParticleRope::InputSetSlack), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
// sym: ??$DataMapInit@VC_PathParticleRope@@@@YAPEAUdatamap_t@@PEAVC_PathParticleRope@@@Z
