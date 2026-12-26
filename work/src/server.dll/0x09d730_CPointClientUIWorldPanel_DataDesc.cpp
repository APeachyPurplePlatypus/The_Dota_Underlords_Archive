// src: str "CPointClientUIWorldPanel" (datamap_t class name), str member / map names below; FUN_09d730
// server.dll 0x09d730 (3360 B): data-description initializer of CPointClientUIWorldPanel (base map CBaseClientUIEntity at 0x113a048).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 27 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"
#include "include/w169_utlvector_dataops.h"

class CUtlSymbolLarge; // src: RTTI of the CUtlVectorDataOps instantiation below

class CBaseClientUIEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPointClientUIWorldPanel : public CBaseClientUIEntity {
public:
    static datamap_t m_DataMap;
    void InputIgnoreUserInput(inputdata_t& inputdata); // src: server.dll:0x9ebe0
    void InputAcceptUserInput(inputdata_t& inputdata); // src: server.dll:0x9ec20
    void InputAddCSSClass(inputdata_t& inputdata); // src: server.dll:0x9ec60
    void InputRemoveCSSClass(inputdata_t& inputdata); // src: server.dll:0x9ecf0
    class NetworkVar_m_vecCSSClasses; // src: RTTI (network-variable change tracker of the vector member)
};

datamap_t CPointClientUIWorldPanel::m_DataMap = { nullptr, 0, "CPointClientUIWorldPanel", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPointClientUIWorldPanel>(CPointClientUIWorldPanel*) {
    typedef CPointClientUIWorldPanel classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseClientUIEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIgnoreInput", 0x7e8, 1, DataDescFlags(6), "ignore_input", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFollowPlayerAcrossTeleport", 0x7ea, 1, DataDescFlags(6), "follow_player_across_teleport", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flWidth", 0x7ec, 1, DataDescFlags(6), "width", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flHeight", 0x7f0, 1, DataDescFlags(6), "height", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDPI", 0x7f4, 1, DataDescFlags(6), "panel_dpi", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flInteractDistance", 0x7f8, 1, DataDescFlags(6), "interact_distance", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDepthOffset", 0x7fc, 1, DataDescFlags(6), "depth_offset", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unOwnerContext", 0x800, 1, DataDescFlags(6), "owner_context", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unHorizontalAlign", 0x804, 1, DataDescFlags(6), "horizontal_align", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unVerticalAlign", 0x808, 1, DataDescFlags(6), "vertical_align", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unOrientation", 0x80c, 1, DataDescFlags(6), "orientation", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAllowInteractionFromAllSceneWorlds", 0x810, 1, DataDescFlags(6), "allow_interaction_from_all_scene_worlds", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_vecCSSClasses", 0x818, 1, DataDescFlags(6), "css_classes", CUtlVectorDataopsInstantiator<2>::GetDataOps(static_cast<CNetworkUtlVectorBase<CUtlSymbolLarge, CPointClientUIWorldPanel::NetworkVar_m_vecCSSClasses, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bOpaque", 0x830, 1, DataDescFlags(6), "opaque", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNoDepth", 0x831, 1, DataDescFlags(6), "ignore_depth", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bRenderBackface", 0x832, 1, DataDescFlags(6), "render_backface", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bLit", 0x7e9, 1, DataDescFlags(6), "lit", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseOffScreenIndicator", 0x833, 1, DataDescFlags(6), "enable_offscreen_indicator", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bExcludeFromSaveGames", 0x834, 1, DataDescFlags(6), "exclude_from_save_games", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bGrabbable", 0x835, 1, DataDescFlags(6), "grabbable", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bOnlyRenderToTexture", 0x836, 1, DataDescFlags(6), "only_render_to_texture", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDisableMipGen", 0x837, 1, DataDescFlags(6), "disable_mip_gen", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nExplicitImageLayout", 0x838, 1, DataDescFlags(6), "explicit_image_layout", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputIgnoreUserInput", 0, 1, 8, "IgnoreUserInput", nullptr, static_cast<inputfunc_t>(&CPointClientUIWorldPanel::InputIgnoreUserInput), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputAcceptUserInput", 0, 1, 8, "AcceptUserInput", nullptr, static_cast<inputfunc_t>(&CPointClientUIWorldPanel::InputAcceptUserInput), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputAddCSSClass", 0, 1, 8, "AddCSSClass", nullptr, static_cast<inputfunc_t>(&CPointClientUIWorldPanel::InputAddCSSClass), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputRemoveCSSClass", 0, 1, 8, "RemoveCSSClass", nullptr, static_cast<inputfunc_t>(&CPointClientUIWorldPanel::InputRemoveCSSClass), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
