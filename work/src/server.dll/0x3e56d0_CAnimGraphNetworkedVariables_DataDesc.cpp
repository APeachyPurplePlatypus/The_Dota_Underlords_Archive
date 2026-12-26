// src: str "CAnimGraphNetworkedVariables" (datamap_t class name), str member / map names below; FUN_3e56d0
// server.dll 0x3e56d0 (1178 B): data-description initializer of CAnimGraphNetworkedVariables (no base map).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"
#include "include/w169_utlvector_dataops.h"

class Quaternion; // src: RTTI of the CUtlVectorDataOps instantiation below
class Vector; // src: RTTI of the CUtlVectorDataOps instantiation below

class CAnimGraphNetworkedVariables {
public:
    static datamap_t m_DataMap;
    class NetworkVar_m_NetBoolVariables; // src: RTTI (network-variable change tracker of the vector member)
    class NetworkVar_m_NetByteVariables; // src: RTTI (network-variable change tracker of the vector member)
    class NetworkVar_m_NetFloatVariables; // src: RTTI (network-variable change tracker of the vector member)
    class NetworkVar_m_NetIntVariables; // src: RTTI (network-variable change tracker of the vector member)
    class NetworkVar_m_NetQuaternionVariables; // src: RTTI (network-variable change tracker of the vector member)
    class NetworkVar_m_NetVectorVariables; // src: RTTI (network-variable change tracker of the vector member)
};

datamap_t CAnimGraphNetworkedVariables::m_DataMap = { nullptr, 0, "CAnimGraphNetworkedVariables", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CAnimGraphNetworkedVariables>(CAnimGraphNetworkedVariables*) {
    typedef CAnimGraphNetworkedVariables classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_NetBoolVariables", 8, 1, 2, nullptr, CUtlVectorDataopsInstantiator<6>::GetDataOps(static_cast<CNetworkUtlVectorBase<bool, CAnimGraphNetworkedVariables::NetworkVar_m_NetBoolVariables, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_NetByteVariables", 0x20, 1, 2, nullptr, CUtlVectorDataopsInstantiator<8>::GetDataOps(static_cast<CNetworkUtlVectorBase<unsigned char, CAnimGraphNetworkedVariables::NetworkVar_m_NetByteVariables, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_NetIntVariables", 0x38, 1, 2, nullptr, CUtlVectorDataopsInstantiator<5>::GetDataOps(static_cast<CNetworkUtlVectorBase<int, CAnimGraphNetworkedVariables::NetworkVar_m_NetIntVariables, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_NetFloatVariables", 0x50, 1, 2, nullptr, CUtlVectorDataopsInstantiator<1>::GetDataOps(static_cast<CNetworkUtlVectorBase<float, CAnimGraphNetworkedVariables::NetworkVar_m_NetFloatVariables, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_NetVectorVariables", 0x68, 1, 2, nullptr, CUtlVectorDataopsInstantiator<3>::GetDataOps(static_cast<CNetworkUtlVectorBase<Vector, CAnimGraphNetworkedVariables::NetworkVar_m_NetVectorVariables, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_NetQuaternionVariables", 0x80, 1, 2, nullptr, CUtlVectorDataopsInstantiator<4>::GetDataOps(static_cast<CNetworkUtlVectorBase<Quaternion, CAnimGraphNetworkedVariables::NetworkVar_m_NetQuaternionVariables, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
