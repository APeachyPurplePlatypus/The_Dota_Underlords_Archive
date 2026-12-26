// src: command registrations client.dll:0x26a14..0x275a4 (names below, "Displays the entity name" ...); public Source SDK
//      game/server/baseentity.cpp CC_Ent_Name, CC_Ent_Text, CC_Ent_BBox and the others: each toggles one debug bit.
// guess: function names, and the names of the bits the public SDK does not have (JOINTS, VIEWOFFSET, VCOLLIDE_WIREFRAME, SELECT,
//        INTERPOLATED_*), after the commands.
#include "source2/client_entity_index_lookup.h"
#include "source2/client_command_args.h"
#include "source2/interfaces/ivengineclient2.h"

// A second global with the engine interface; client.dll:0x111bea8, "Source2EngineToClient001" in the interface table. guess: name
extern IVEngineClient2* g_pEngineToClient;

// src: public Source SDK baseentity.h debug overlay bits
enum DebugOverlayBits_t : uint64_t {
    OVERLAY_TEXT_BIT = 0x1,
    OVERLAY_NAME_BIT = 0x2,
    OVERLAY_BBOX_BIT = 0x4,
    OVERLAY_PIVOT_BIT = 0x8,
    OVERLAY_MESSAGE_BIT = 0x10,
    OVERLAY_ABSBOX_BIT = 0x20,
    OVERLAY_RBOX_BIT = 0x40,
    OVERLAY_ATTACHMENTS_BIT = 0x100,
    OVERLAY_INTERPOLATED_ATTACHMENTS_BIT = 0x200,
    OVERLAY_INTERPOLATED_PIVOT_BIT = 0x400,
    OVERLAY_SKELETON_BIT = 0x800,
    OVERLAY_INTERPOLATED_SKELETON_BIT = 0x1000,
    OVERLAY_HITBOX_BIT = 0x4000,
    OVERLAY_INTERPOLATED_HITBOX_BIT = 0x8000,
    OVERLAY_SELECT_BIT = 0x20000,
    OVERLAY_JOINTS_BIT = 0x40000,
    OVERLAY_VIEWOFFSET_BIT = 0x800000000,
    OVERLAY_VCOLLIDE_WIREFRAME_BIT = 0x1000000000,
};

// src: public Source SDK SetDebugBits; client.dll:0x2ae660, which also takes a float
void SetDebugBits(C_BasePlayer* pPlayer, const char* name, uint64_t bit, float flDuration = 0.0f); // guess: flDuration

// client.dll:0x2af470 (216 B): cl_ent_name
void CC_ClEntName(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_NAME_BIT);
}

// client.dll:0x2af5f0 (216 B): cl_ent_text
void CC_ClEntText(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_TEXT_BIT);
}

// client.dll:0x2aff40 (216 B): cl_ent_bbox
void CC_ClEntBBox(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_BBOX_BIT);
}

// client.dll:0x2b0020 (216 B): cl_ent_absbox
void CC_ClEntAbsBox(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_ABSBOX_BIT);
}

// client.dll:0x2b0100 (216 B): cl_ent_attachments
void CC_ClEntAttachments(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_ATTACHMENTS_BIT);
}

// client.dll:0x2b01e0 (216 B): cl_ent_joints
void CC_ClEntJoints(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_JOINTS_BIT);
}

// client.dll:0x2b02c0 (220 B): cl_ent_viewoffset
void CC_ClEntViewOffset(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_VIEWOFFSET_BIT);
}

// client.dll:0x2b03a0 (216 B): cl_ent_pivot
void CC_ClEntPivot(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_PIVOT_BIT);
}

// client.dll:0x2b0480 (216 B): cl_ent_skeleton
void CC_ClEntSkeleton(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_SKELETON_BIT);
}

// client.dll:0x2b0560 (216 B): cl_ent_hitbox
void CC_ClEntHitBox(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_HITBOX_BIT);
}

// client.dll:0x2b0640 (220 B): cl_ent_vcollide_wireframe, cli_ent_vcollide_wireframe
void CC_ClEntVCollideWireframe(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_VCOLLIDE_WIREFRAME_BIT);
}

// client.dll:0x2b0720 (216 B): cl_ent_select
void CC_ClEntSelect(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_SELECT_BIT);
}

// client.dll:0x2b0800 (216 B): cl_ent_messages
void CC_ClEntMessages(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_MESSAGE_BIT);
}

// client.dll:0x2b2170 (216 B): ent_rbox
void CC_ClEntRBox(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_RBOX_BIT);
}

// client.dll:0x2b2250 (216 B): cli_ent_pivot
void CC_ClEntInterpolatedPivot(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_INTERPOLATED_PIVOT_BIT);
}

// client.dll:0x2b2330 (216 B): cli_ent_skeleton
void CC_ClEntInterpolatedSkeleton(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_INTERPOLATED_SKELETON_BIT);
}

// client.dll:0x2b2410 (216 B): cli_ent_hitbox
void CC_ClEntInterpolatedHitBox(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_INTERPOLATED_HITBOX_BIT);
}

// client.dll:0x2b24f0 (216 B): cli_ent_attachments
void CC_ClEntInterpolatedAttachments(const CCommandContext& context, const CCommand& args) {
    const char* pszName = args[1];
    CEntityIndex nPlayerIndex = g_pEngineToClient->GetLocalPlayer(context.m_nPlayerSlot);
    SetDebugBits(UTIL_PlayerByIndex(nPlayerIndex), pszName, OVERLAY_INTERPOLATED_ATTACHMENTS_BIT);
}
