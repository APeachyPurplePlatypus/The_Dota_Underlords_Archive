// src: str "CRopeKeyframe" (datamap_t class name), str member / map names below; FUN_9301d0
// server.dll 0x9301d0 (3607 B): data-description initializer of CRopeKeyframe (base map CBaseModelEntity at 0x117cac0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 32 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CBaseModelEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CRopeKeyframe : public CBaseModelEntity {
public:
    static datamap_t m_DataMap;
    void InputSetScrollSpeed(inputdata_t& inputdata); // src: server.dll:0x9336e0
    void InputSetForce(inputdata_t& inputdata); // src: server.dll:0x9328e0
    void InputBreak(inputdata_t& inputdata); // src: server.dll:0x932930
};

datamap_t CRopeKeyframe::m_DataMap = { nullptr, 0, "CRopeKeyframe", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CRopeKeyframe>(CRopeKeyframe*) {
    typedef CRopeKeyframe classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(58), "m_RopeFlags", 0x640, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(2), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iNextLinkName", 0x648, 1, DataDescFlags(6), "NextKey", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(7), "m_Slack", 0x650, 1, DataDescFlags(6), "Slack", nullptr, nullptr, nullptr, DataDescFieldSize(2), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_Width", 0x654, 1, DataDescFlags(6), "Width", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_TextureScale", 0x658, 1, DataDescFlags(6), "TextureScale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nSegments", 0x65c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bConstrainBetweenEndpoints", 0x65d, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_strRopeMaterialModel", 0x660, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(41), "m_iRopeMaterialModelIndex", 0x668, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_Subdiv", 0x670, 1, DataDescFlags(6), "Subdiv", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(7), "m_RopeLength", 0x672, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(2), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_fLockedPoints", 0x674, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bCreatedFromMapFile", 0x675, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flScrollSpeed", 0x678, 1, DataDescFlags(6), "ScrollSpeed", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartPointValid", 0x67c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEndPointValid", 0x67d, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hStartPoint", 0x680, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hEndPoint", 0x684, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(7), "m_iStartAttachment", 0x688, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(2), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(7), "m_iEndAttachment", 0x68a, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(2), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetScrollSpeed", 0, 1, 8, "SetScrollSpeed", nullptr, static_cast<inputfunc_t>(&CRopeKeyframe::InputSetScrollSpeed), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "InputSetForce", 0, 1, 8, "SetForce", nullptr, static_cast<inputfunc_t>(&CRopeKeyframe::InputSetForce), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputBreak", 0, 1, 8, "Break", nullptr, static_cast<inputfunc_t>(&CRopeKeyframe::InputBreak), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nChangeCount", 0x671, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "Breakable", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "Collide", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "Barbed", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "UseWind", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "Dangling", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "Type", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "RopeShader", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "RopeMaterial", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
