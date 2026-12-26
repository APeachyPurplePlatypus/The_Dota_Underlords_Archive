// src: str "CBaseFlex" (datamap_t class name), str member / map names below; FUN_067010
// server.dll 0x067010 (596 B): data-description initializer of CBaseFlex (base map CBaseAnimatingOverlay at 0x117cba0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"
#include "include/w169_utlvector_dataops.h"

class CBaseAnimatingOverlay { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CBaseFlex : public CBaseAnimatingOverlay {
public:
    static datamap_t m_DataMap;
    class NetworkVar_m_flexWeight; // src: RTTI (network-variable change tracker of the vector member)
};

datamap_t CBaseFlex::m_DataMap = { nullptr, 0, "CBaseFlex", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CBaseFlex>(CBaseFlex*) {
    typedef CBaseFlex classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseAnimatingOverlay::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_blinktoggle", 0x7c4, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bUpdateLayerPriorities", 0x828, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_flexWeight", 0x7a0, 1, 2, nullptr, CUtlVectorDataopsInstantiator<1>::GetDataOps(static_cast<CNetworkUtlVectorBase<float, CBaseFlex::NetworkVar_m_flexWeight, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_viewtarget", 0x7b8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flAllowResponsesEndTime", 0x820, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flLastFlexAnimationTime", 0x824, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
