// src: str "CBaseEntity" (datamap_t class name), str member / map names below; FUN_7d22c0
// server.dll 0x7d22c0 (14320 B): data-description initializer of CBaseEntity (no base map).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 125 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
// The +0x38 slot holds enum type names here, so this table uses the variant header with an untyped +0x38.
#include "include/w183_datadesc_baseentity.h" // CBaseEntity with the members its table names

#include "include/w170_utlvector_dataops.h"
struct ResponseContext_t; // src: RTTI of a CUtlVectorDataOps instantiation below
// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

template <class T> class CEntityComponentDataOps : public CDefSaveRestoreOps { // src: RTTI (vtable of the objects below); members not needed here
};
class CBodyComponent; // src: RTTI (template argument below)
extern CEntityComponentDataOps<CBodyComponent> g_SaveRestoreOps_1183c78; // src: server.dll:0x1183c78
class CScriptComponent; // src: RTTI (template argument below)
extern CEntityComponentDataOps<CScriptComponent> g_SaveRestoreOps_1183c80; // src: server.dll:0x1183c80
class CThinkContextsSaveDataOps : public CDefSaveRestoreOps { // src: RTTI (vtable of the object below); members not needed here
};
extern CThinkContextsSaveDataOps g_SaveRestoreOps_1183e50; // src: server.dll:0x1183e50
extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CBodyComponent { // src: str "CBodyComponent" (class name of the embedded datamap_t at server.dll:0x113c3e8)
public:
    static datamap_t m_DataMap;
};
class CNetworkTransmitComponent { // src: str "CNetworkTransmitComponent" (class name of the embedded datamap_t at server.dll:0x113a2a0)
public:
    static datamap_t m_DataMap;
};
class CScriptComponent { // src: str "CScriptComponent" (class name of the embedded datamap_t at server.dll:0x1117f80)
public:
    static datamap_t m_DataMap;
};

datamap_t CBaseEntity::m_DataMap = { nullptr, 0, "CBaseEntity", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CBaseEntity>(CBaseEntity*) {
    typedef CBaseEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iGlobalname", 0x240, 1, DataDescFlags(7), "globalname", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nMinCPULevel", 0x334, 1, DataDescFlags(6), "mincpulevel", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nMaxCPULevel", 0x335, 1, DataDescFlags(6), "maxcpulevel", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nMinGPULevel", 0x336, 1, DataDescFlags(6), "mingpulevel", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nMaxGPULevel", 0x337, 1, DataDescFlags(6), "maxgpulevel", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iHammerID", 0x250, 1, DataDescFlags(6), "hammerid", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flSpeed", 0x24c, 1, DataDescFlags(6), "speed", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flAnimTime", 0x230, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flSimulationTime", 0x234, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flCreateTime", 0x238, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(16), "m_nLastThinkTick", 0x19c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszPrivateVScripts", 8, 1, DataDescFlags(0x4006), "vscripts", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_CScriptComponent", 0x30, 1, 0, nullptr, &g_SaveRestoreOps_1183c80, nullptr, &CScriptComponent::m_DataMap, 8, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(16), "m_nNextThinkTick", 0x258, 1, DataDescFlags(6), "nextthink", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_fEffects", 0x320, 1, DataDescFlags(6), "effects", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_aThinkFunctions", 0x180, 1, 2, nullptr, &g_SaveRestoreOps_1183e50, nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_ResponseContexts", 0x1c0, 1, 2, nullptr, CUtlVectorDataopsInstantiator<10>::GetDataOps(static_cast<CUtlVector<ResponseContext_t, CUtlMemory<ResponseContext_t, int>>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszResponseContext", 0x1d8, 1, DataDescFlags(6), "ResponseContext", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(19), "m_think", 0x1b8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(19), "m_pfnTouch", 0x1e0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(19), "m_pfnUse", 0x1e8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(19), "m_pfnBlocked", 0x1f0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(19), "m_pfnMoveDone", 0x1f8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_lifeState", 0x208, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_takedamage", 0x209, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iMaxHealth", 0x204, 1, DataDescFlags(6), "max_health", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_target", 0x218, 1, DataDescFlags(6), "target", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszDamageFilterName", 0x228, 1, DataDescFlags(6), "damagefilter", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hDamageFilter", 0x224, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iEFlags", 0x33c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_MoveType", 0x20d, 1, DataDescFlags(0x100006), "MoveType", nullptr, nullptr, "MoveType_t", DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_MoveCollide", 0x20c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hOwnerEntity", 0x31c, 1, DataDescFlags(6), "owner", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flElasticity", 0x32c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iInitialTeamNum", 0x410, 1, DataDescFlags(0xe), "TeamNum", nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_iTeamNum", 0x23f, 1, DataDescFlags(6), "teamnumber", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_iSentToClients", 0x248, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hGroundEntity", 0x324, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flGroundChangeTime", 0x424, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecBaseVelocity", 0x300, 1, DataDescFlags(6), "basevelocity", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecAbsVelocity", 0x28c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "m_vecAngVelocity", 0x418, 1, DataDescFlags(6), "avelocity", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nWaterLevel", 0x331, 1, DataDescFlags(6), "waterlevel", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nWaterType", 0x33b, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_pBlocker", 0x434, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flGravity", 0x428, 1, DataDescFlags(6), "gravity", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFriction", 0x328, 1, DataDescFlags(6), "friction", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLocalTime", 0x438, 1, DataDescFlags(6), "ltime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flVPhysicsUpdateLocalTime", 0x43c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMoveDoneTime", 0x220, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nPushEnumCount", 0x30c, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(43), "m_vecVelocity", 0x298, 1, DataDescFlags(6), "velocity", nullptr, nullptr, nullptr, DataDescFieldSize(96), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_iTextureFrameIndex", 0x338, 1, DataDescFlags(6), "texframeindex", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bSimulatedEveryTick", 0x332, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAnimatedEveryTick", 0x333, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_spawnflags", 0x254, 1, DataDescFlags(6), "spawnflags", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bClientSideRagdoll", 0x23c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_fFlags", 0x288, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(16), "m_nSimulationTick", 0x25c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nWaterTouch", 0x20e, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nSlimeTouch", 0x20f, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bRestoreInHierarchy", 0x210, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flNavIgnoreUntilTime", 0x414, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetTeam", 0, 1, 8, "SetTeam", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputSetTeam), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDisableLowViolence", 0x33a, 1, DataDescFlags(6), "disablelowviolence", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputKill", 0, 1, 8, "Kill", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputKill), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputKillHierarchy", 0, 1, 8, "KillHierarchy", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputKillHierarchy), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputUse", 0, 1, 8, "Use", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputUse), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputAlternativeSorting", 0, 1, 8, "AlternativeSorting", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputAlternativeSorting), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetParent", 0, 1, 8, "SetParent", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputSetParent), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetParentAttachment", 0, 1, 8, "SetParentAttachment", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputSetParentAttachment), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetParentAttachmentMaintainOffset", 0, 1, 8, "SetParentAttachmentMaintainOffset", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputSetParentAttachmentMaintainOffset), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputClearParent", 0, 1, 8, "ClearParent", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputClearParent), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetDamageFilter", 0, 1, 8, "SetDamageFilter", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputSetDamageFilter), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnableDamageForces", 0, 1, 8, "EnableDamageForces", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputEnableDamageForces), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisableDamageForces", 0, 1, 8, "DisableDamageForces", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputDisableDamageForces), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputDispatchResponse", 0, 1, 8, "DispatchResponse", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputDispatchResponse), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputAddContext", 0, 1, 8, "AddContext", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputAddContext), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputRemoveContext", 0, 1, 8, "RemoveContext", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputRemoveContext), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputClearContext", 0, 1, 8, "ClearContext", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputClearContext), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisableShadow", 0, 1, 8, "DisableShadow", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputDisableShadow), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnableShadow", 0, 1, 8, "EnableShadow", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputEnableShadow), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputFireUser1", 0, 1, 8, "FireUser1", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputFireUser1), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputFireUser2", 0, 1, 8, "FireUser2", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputFireUser2), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputFireUser3", 0, 1, 8, "FireUser3", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputFireUser3), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputFireUser4", 0, 1, 8, "FireUser4", nullptr, static_cast<inputfunc_t>(&CBaseEntity::InputFireUser4), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnUser1", 0x370, 1, DataDescFlags(0x16), "OnUser1", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnUser2", 0x398, 1, DataDescFlags(0x16), "OnUser2", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnUser3", 0x3c0, 1, DataDescFlags(0x16), "OnUser3", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnUser4", 0x3e8, 1, DataDescFlags(0x16), "OnUser4", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnKilled", 0x260, 1, DataDescFlags(0x16), "OnKilled", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseEntity", "SUB_Remove"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseEntity::SUB_Remove)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseEntity", "SUB_RemoveIfUncarried"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseEntity::SUB_RemoveIfUncarried)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseEntity", "SUB_DoNothing"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseEntity::SUB_DoNothing)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseEntity", "SUB_Vanish"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseEntity::SUB_Vanish)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseEntity", "SUB_CallUseToggle"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseEntity::SUB_CallUseToggle)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseEntity", "FrictionRevertThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseEntity::FrictionRevertThink)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseEntity", "FakeScriptThinkFunc"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseEntity::FakeScriptThinkFunc)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hEffectEntity", 0x318, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_DamageModifiers", 0x340, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bLagCompensate", 0x42d, 1, DataDescFlags(6), "LagCompensate", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iHealth", 0x200, 1, DataDescFlags(6), "health", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_CBodyComponent", 0x38, 1, 2, nullptr, &g_SaveRestoreOps_1183c78, nullptr, &CBodyComponent::m_DataMap, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_NetworkTransmitComponent", 0x40, 1, 2, nullptr, nullptr, nullptr, &CNetworkTransmitComponent::m_DataMap, 320, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_iCurrentThinkContext", 0x198, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_pGameSceneNode", 0x1a0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_isSteadyState", 0x1a8, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_lastNetworkChange", 0x1b0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bIsNPC", 0x20a, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bIsDACNPC", 0x20b, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_ubInterpolationFrame", 0x23d, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_PreStasisMoveType", 0x23e, 1, DataDescFlags(0x100002), nullptr, nullptr, nullptr, "MoveType_t", DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_pCollision", 0x310, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_Gender", 0x330, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bSessionPersister", 0x339, 1, DataDescFlags(6), "session_persister", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNetworkQuantizeOriginAndAngles", 0x42c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flOverriddenFriction", 0x430, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "angles", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "origin", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(42), "model", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "ownername", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "disableshadows", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "disablereceiveshadows", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "nodamageforces", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "angle", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
