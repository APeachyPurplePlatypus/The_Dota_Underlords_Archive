// src: str "C_PointClientUIWorldPanel" (datamap_t class name), str member / map names below; FUN_07dad0
// client.dll 0x07dad0 (3401 B): data-description initializer of C_PointClientUIWorldPanel (base map C_BaseClientUIEntity at 0x10529b8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 28 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"
#include "include/w183_saverestore_utlvector.h"

// src: RTTI .?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@VCUtlSymbolLarge@@VNetworkVar_m_vecCSSClasses@C_PointClientUIWorldPanel@@$0?0@@$01@@
class CUtlSymbolLarge;
template <class Type, class Changer, int nIndex> class CNetworkUtlVectorBase;

class C_BaseClientUIEntity : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_PointClientUIWorldPanel : public C_BaseClientUIEntity {
public:
    static datamap_t m_DataMap;
    class NetworkVar_m_vecCSSClasses; // src: RTTI (CNetworkUtlVector member changer)
};

datamap_t C_PointClientUIWorldPanel::m_DataMap = { nullptr, 0, "C_PointClientUIWorldPanel", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_PointClientUIWorldPanel>(C_PointClientUIWorldPanel*) {
    typedef C_PointClientUIWorldPanel classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseClientUIEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIgnoreInput", 0x8d0, 1, DataDescFlags(6), "ignore_input", nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFollowPlayerAcrossTeleport", 0x8d2, 1, DataDescFlags(6), "follow_player_across_teleport", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flWidth", 0x8d4, 1, DataDescFlags(6), "width", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flHeight", 0x8d8, 1, DataDescFlags(6), "height", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDPI", 0x8dc, 1, DataDescFlags(6), "panel_dpi", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flInteractDistance", 0x8e0, 1, DataDescFlags(6), "interact_distance", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDepthOffset", 0x8e4, 1, DataDescFlags(6), "depth_offset", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unOwnerContext", 0x8e8, 1, DataDescFlags(6), "owner_context", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unHorizontalAlign", 0x8ec, 1, DataDescFlags(6), "horizontal_align", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unVerticalAlign", 0x8f0, 1, DataDescFlags(6), "vertical_align", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unOrientation", 0x8f4, 1, DataDescFlags(6), "orientation", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAllowInteractionFromAllSceneWorlds", 0x8f8, 1, DataDescFlags(6), "allow_interaction_from_all_scene_worlds", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_vecCSSClasses", 0x900, 1, DataDescFlags(6), "css_classes", CUtlVectorDataopsInstantiator<2>::GetDataOps(static_cast<CNetworkUtlVectorBase<CUtlSymbolLarge, C_PointClientUIWorldPanel::NetworkVar_m_vecCSSClasses, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bOpaque", 0x918, 1, DataDescFlags(6), "opaque", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNoDepth", 0x919, 1, DataDescFlags(6), "ignore_depth", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bRenderBackface", 0x91a, 1, DataDescFlags(6), "render_backface", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bLit", 0x8d1, 1, DataDescFlags(6), "lit", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseOffScreenIndicator", 0x91b, 1, DataDescFlags(6), "enable_offscreen_indicator", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bExcludeFromSaveGames", 0x91c, 1, DataDescFlags(6), "exclude_from_save_games", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bGrabbable", 0x91d, 1, DataDescFlags(6), "grabbable", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bOnlyRenderToTexture", 0x91e, 1, DataDescFlags(6), "only_render_to_texture", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDisableMipGen", 0x91f, 1, DataDescFlags(6), "disable_mip_gen", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nExplicitImageLayout", 0x920, 1, DataDescFlags(6), "explicit_image_layout", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(41), "m_hPanelOverrideMaterial", 0x8c0, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bForceRecreateNextUpdate", 0x728, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bMoveViewToPlayerNextThink", 0x729, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bCheckCSSClasses", 0x72a, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(22), "m_matAnchorDelta", 0x72c, 1, 0, nullptr, nullptr, nullptr, nullptr, 48, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
// sym: ??$DataMapInit@VC_PointClientUIWorldPanel@@@@YAPEAUdatamap_t@@PEAVC_PointClientUIWorldPanel@@@Z
