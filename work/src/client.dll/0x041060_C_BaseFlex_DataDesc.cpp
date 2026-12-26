// src: str "C_BaseFlex" (datamap_t class name), str member / map names below; FUN_041060
// client.dll 0x041060 (379 B): data-description initializer of C_BaseFlex (base map C_BaseAnimatingOverlay at 0x107d1d0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 3 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"
#include "include/w171_saverestore_utlvector.h"

// src: RTTI .?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@MVNetworkVar_m_flexWeight@C_BaseFlex@@$0?0@@$00@@
template <class Type, class Changer, int nIndex> class CNetworkUtlVectorBase;

class C_BaseAnimatingOverlay : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_BaseFlex : public C_BaseAnimatingOverlay {
public:
    static datamap_t m_DataMap;
    class NetworkVar_m_flexWeight; // src: RTTI (CNetworkUtlVector member changer)
};

datamap_t C_BaseFlex::m_DataMap = { nullptr, 0, "C_BaseFlex", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<C_BaseFlex>(C_BaseFlex*) {
    typedef C_BaseFlex classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseAnimatingOverlay::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_blinktoggle", 0x8d0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_flexWeight", 0x8b8, 1, 2, nullptr, CUtlVectorDataopsInstantiator<1>::GetDataOps(static_cast<CNetworkUtlVectorBase<float, C_BaseFlex::NetworkVar_m_flexWeight, -1>*>(nullptr)), nullptr, nullptr, 24, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_viewtarget", 0x8a0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
