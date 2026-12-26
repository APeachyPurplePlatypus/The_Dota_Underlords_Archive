// src: str "C_PointClientUIHUD" (datamap_t class name), str member / map names below; FUN_07c720
// client.dll 0x07c720 (1723 B): data-description initializer of C_PointClientUIHUD (base map C_BaseClientUIEntity at 0x10529b8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 13 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"
#include "include/w183_saverestore_utlvector.h"

// src: RTTI .?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@VCUtlSymbolLarge@@VNetworkVar_m_vecCSSClasses@C_PointClientUIHUD@@$0?0@@$01@@
class CUtlSymbolLarge;
template <class Type, class Changer, int nIndex> class CNetworkUtlVectorBase;

class C_BaseClientUIEntity : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_PointClientUIHUD : public C_BaseClientUIEntity {
public:
    static datamap_t m_DataMap;
    class NetworkVar_m_vecCSSClasses; // src: RTTI (CNetworkUtlVector member changer)
};

datamap_t C_PointClientUIHUD::m_DataMap = { nullptr, 0, "C_PointClientUIHUD", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_PointClientUIHUD>(C_PointClientUIHUD*) {
    typedef C_PointClientUIHUD classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseClientUIEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIgnoreInput", 0x898, 1, DataDescFlags(6), "ignore_input", nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flWidth", 0x89c, 1, DataDescFlags(6), "width", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flHeight", 0x8a0, 1, DataDescFlags(6), "height", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDPI", 0x8a4, 1, DataDescFlags(6), "panel_dpi", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flInteractDistance", 0x8a8, 1, DataDescFlags(6), "interact_distance", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDepthOffset", 0x8ac, 1, DataDescFlags(6), "depth_offset", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unOwnerContext", 0x8b0, 1, DataDescFlags(6), "owner_context", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unHorizontalAlign", 0x8b4, 1, DataDescFlags(6), "horizontal_align", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unVerticalAlign", 0x8b8, 1, DataDescFlags(6), "vertical_align", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unOrientation", 0x8bc, 1, DataDescFlags(6), "orientation", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAllowInteractionFromAllSceneWorlds", 0x8c0, 1, DataDescFlags(6), "allow_interaction_from_all_scene_worlds", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_vecCSSClasses", 0x8c8, 1, DataDescFlags(6), "css_classes", CUtlVectorDataopsInstantiator<2>::GetDataOps(static_cast<CNetworkUtlVectorBase<CUtlSymbolLarge, C_PointClientUIHUD::NetworkVar_m_vecCSSClasses, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bCheckCSSClasses", 0x728, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
// sym: ??$DataMapInit@VC_PointClientUIHUD@@@@YAPEAUdatamap_t@@PEAVC_PointClientUIHUD@@@Z
