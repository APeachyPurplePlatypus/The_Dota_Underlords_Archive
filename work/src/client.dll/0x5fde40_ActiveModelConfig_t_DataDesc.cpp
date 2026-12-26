// src: str "ActiveModelConfig_t" (datamap_t class name), str member / map names below; FUN_5fde40
// client.dll 0x5fde40 (664 B, chained): data-description initializer of ActiveModelConfig_t (no base map).
// Client twin of server.dll 0x703050 (work/src/server.dll/0x703050_ActiveModelConfig_t_DataDesc.cpp): same
// code and table; the client build names the handle's class by its client spelling (shared code, client
// headers #define CBaseModelEntity C_BaseModelEntity), as the ops object's RTTI shows:
// .?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@V?$CHandle@VC_BaseModelEntity@@@@VNetworkVar_m_AssociatedEntities@ActiveModelConfig_t@@$0?0@@$0N@@@
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFieldSize() marks the sizes the shipped table computes at run time (see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"
#include "include/w183_saverestore_utlvector.h"

class C_BaseModelEntity; // src: RTTI of the CUtlVectorDataOps instantiation below
class CUtlSymbolLarge; // src: RTTI of the CUtlVectorDataOps instantiation below
template <class T> class CHandle;
template <class Type, class Changer, int nIndex> class CNetworkUtlVectorBase;

class ActiveModelConfig_t {
public:
    static datamap_t m_DataMap;
    class NetworkVar_m_AssociatedEntities; // src: RTTI (network-variable change tracker of the vector member)
    class NetworkVar_m_AssociatedEntityNames; // src: RTTI (network-variable change tracker of the vector member)
};

datamap_t ActiveModelConfig_t::m_DataMap = { nullptr, 0, "ActiveModelConfig_t", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<ActiveModelConfig_t>(ActiveModelConfig_t*) {
    typedef ActiveModelConfig_t classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_Handle", 0xc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_Name", 0x10, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_AssociatedEntities", 0x18, 1, 2, nullptr, CUtlVectorDataopsInstantiator<13>::GetDataOps(static_cast<CNetworkUtlVectorBase<CHandle<C_BaseModelEntity>, ActiveModelConfig_t::NetworkVar_m_AssociatedEntities, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_AssociatedEntityNames", 0x30, 1, 2, nullptr, CUtlVectorDataopsInstantiator<2>::GetDataOps(static_cast<CNetworkUtlVectorBase<CUtlSymbolLarge, ActiveModelConfig_t::NetworkVar_m_AssociatedEntityNames, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
