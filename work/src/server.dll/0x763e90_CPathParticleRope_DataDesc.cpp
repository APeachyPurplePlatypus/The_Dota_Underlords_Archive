// src: str "CPathParticleRope" (datamap_t class name), str member / map names below; FUN_763e90
// server.dll 0x763e90 (3352 B): data-description initializer of CPathParticleRope (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 24 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"
#include "include/w169_utlvector_dataops.h"

class CUtlSymbolLarge; // src: RTTI of the CUtlVectorDataOps instantiation below
class Vector; // src: RTTI of the CUtlVectorDataOps instantiation below

class CPathParticleRope : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputStart(inputdata_t& inputdata); // src: server.dll:0x766700
    void InputStop(inputdata_t& inputdata); // src: server.dll:0x7667c0
    void InputStopEndCap(inputdata_t& inputdata); // src: server.dll:0x766810
    void InputDestroy(inputdata_t& inputdata); // src: server.dll:0x766860
    void InputDisablePin(inputdata_t& inputdata); // src: server.dll:0x7668b0
    void InputSetRadius(inputdata_t& inputdata); // src: server.dll:0x766920
    void InputSetSlack(inputdata_t& inputdata); // src: server.dll:0x766980
    class NetworkVar_m_PathNodes_Color; // src: RTTI (network-variable change tracker of the vector member)
    class NetworkVar_m_PathNodes_PinEnabled; // src: RTTI (network-variable change tracker of the vector member)
    class NetworkVar_m_PathNodes_Position; // src: RTTI (network-variable change tracker of the vector member)
    class NetworkVar_m_PathNodes_RadiusScale; // src: RTTI (network-variable change tracker of the vector member)
    class NetworkVar_m_PathNodes_TangentIn; // src: RTTI (network-variable change tracker of the vector member)
    class NetworkVar_m_PathNodes_TangentOut; // src: RTTI (network-variable change tracker of the vector member)
};

datamap_t CPathParticleRope::m_DataMap = { nullptr, 0, "CPathParticleRope", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPathParticleRope>(CPathParticleRope*) {
    typedef CPathParticleRope classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartActive", 0x440, 1, DataDescFlags(6), "start_active", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxSimulationTime", 0x444, 1, DataDescFlags(6), "max_simulation_time", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszEffectName", 0x448, 1, DataDescFlags(6), "effect_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flParticleSpacing", 0x468, 1, DataDescFlags(6), "particle_spacing", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flSlack", 0x46c, 1, DataDescFlags(6), "slack", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flRadius", 0x470, 1, DataDescFlags(6), "radius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_ColorTint", 0x474, 1, DataDescFlags(6), "color_tint", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "pathNodes", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_iEffectIndex", 0x480, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nEffectState", 0x478, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_Name", 0x450, 1, 2, nullptr, CUtlVectorDataopsInstantiator<2>::GetDataOps(static_cast<CUtlVector<CUtlSymbolLarge, CUtlMemory<CUtlSymbolLarge, int>>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_Position", 0x488, 1, 2, nullptr, CUtlVectorDataopsInstantiator<3>::GetDataOps(static_cast<CNetworkUtlVectorBase<Vector, CPathParticleRope::NetworkVar_m_PathNodes_Position, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_TangentIn", 0x4a0, 1, 2, nullptr, CUtlVectorDataopsInstantiator<3>::GetDataOps(static_cast<CNetworkUtlVectorBase<Vector, CPathParticleRope::NetworkVar_m_PathNodes_TangentIn, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_TangentOut", 0x4b8, 1, 2, nullptr, CUtlVectorDataopsInstantiator<3>::GetDataOps(static_cast<CNetworkUtlVectorBase<Vector, CPathParticleRope::NetworkVar_m_PathNodes_TangentOut, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_Color", 0x4d0, 1, 2, nullptr, CUtlVectorDataopsInstantiator<3>::GetDataOps(static_cast<CNetworkUtlVectorBase<Vector, CPathParticleRope::NetworkVar_m_PathNodes_Color, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_PinEnabled", 0x4e8, 1, 2, nullptr, CUtlVectorDataopsInstantiator<6>::GetDataOps(static_cast<CNetworkUtlVectorBase<bool, CPathParticleRope::NetworkVar_m_PathNodes_PinEnabled, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_PathNodes_RadiusScale", 0x500, 1, 2, nullptr, CUtlVectorDataopsInstantiator<1>::GetDataOps(static_cast<CNetworkUtlVectorBase<float, CPathParticleRope::NetworkVar_m_PathNodes_RadiusScale, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStart", 0, 1, 8, "Start", nullptr, static_cast<inputfunc_t>(&CPathParticleRope::InputStart), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStop", 0, 1, 8, "Stop", nullptr, static_cast<inputfunc_t>(&CPathParticleRope::InputStop), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopEndCap", 0, 1, 8, "StopPlayEndCap", nullptr, static_cast<inputfunc_t>(&CPathParticleRope::InputStopEndCap), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDestroy", 0, 1, 8, "DestroyImmediately", nullptr, static_cast<inputfunc_t>(&CPathParticleRope::InputDestroy), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputDisablePin", 0, 1, 8, "DisablePin", nullptr, static_cast<inputfunc_t>(&CPathParticleRope::InputDisablePin), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetRadius", 0, 1, 8, "SetRadius", nullptr, static_cast<inputfunc_t>(&CPathParticleRope::InputSetRadius), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetSlack", 0, 1, 8, "SetSlack", nullptr, static_cast<inputfunc_t>(&CPathParticleRope::InputSetSlack), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
