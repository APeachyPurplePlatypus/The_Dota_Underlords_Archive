#pragma once
// src: RTTI (.?AVC_PropHMDAvatar@@ in client.dll:0x88cba0, 0x88d1a0);
//      schema (work/schemas/client.dll.json C_PropHMDAvatar, sizeof 0x9c0, base C_PropVRTrackedObject)
// Canonical Source 2 C_PropHMDAvatar header (reads client_prop_vr_hand.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_prop_vr_hand.h"
#include "tier1/convar.h"

extern ConVar vr_panel_view_focus_max_distance; // src: client.dll:0x11762e0 (init 0x052d20 str "vr_panel_view_focus_max_distance")
extern void UpdateVRPanelViewFocus(Vector vecOrigin, const QAngle& qAngles, float flMaxDistance, float flFOV); // src: client.dll:0x07b4b0; guess: name

struct CHMDAvatarThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

extern CHMDAvatarThinkList g_HMDAvatarThinkList; // src: client.dll:0x10bda30

extern void HMDAvatar_BaseOnPostData(C_PropVRTrackedObject* pObj, int32_t nUpdateType); // src: client.dll:0x88ca60
extern void HMDAvatar_ClientThinkThunk();                                               // src: client.dll:0x08fbfc

extern void HMDAvatarTransformPoint(Vector* pOut, const Vector& vIn, const VRMatrix3x4_t& mat); // src: client.dll:0xad5770

class C_PropHMDAvatar : public C_PropVRTrackedObject {
public:
    // two integers each: data description client.dll:0x8869a0 (FIELD_INTEGER, 2)
    int32_t m_hLiteralControllerSlots[2]; // +0x990 (2448)
    int32_t m_hLogicalControllerSlots[2]; // +0x998 (2456)
    CBaseHandle m_hVRControllers[4];    // +0x9a0 (2464, span 16 B)
    CBaseHandle m_hCloseCaption;        // +0x9b0 (2480)
    bool m_bLocalHMDPoseValid;          // +0x9b4 (2484)
    uint8_t m_nAlign9B5[3];             // +0x9b5..+0x9b8
    float m_flLastZPos;                 // +0x9b8 (2488)
    uint32_t m_nAlign9BC;               // +0x9bc..+0x9c0

    CVRSceneNodeView* AvatarSceneNode() const {
        return static_cast<CVRSceneNodeView*>(static_cast<void*>(m_pGameSceneNode));
    }

    // The controller slot of a literal hand (0 left, 1 right); slot 0 for any other value.
    // guess: name; expanded in client.dll:0x8794e0 and 0x87a300
    int GetLiteralControllerSlot(int nLiteralHand) const {
        return nLiteralHand >= 0 && nLiteralHand < 2 ? m_hLiteralControllerSlots[nLiteralHand] : 0;
    }

    void OnPostData(int32_t nUpdateType); // src: client.dll:0x886d00
    bool Simulate(); // vtable slot 84 (+0x2a0), src: client.dll:0x886d60; guess: name
    void OnDataChanged(int32_t nUpdateType);
    void GetTransformedClientOrigin(Vector* pOut) const;
};
static_assert(offsetof(C_PropHMDAvatar, m_hLiteralControllerSlots) == 0x990, "C_PropHMDAvatar::m_hLiteralControllerSlots");
static_assert(offsetof(C_PropHMDAvatar, m_hCloseCaption) == 0x9b0, "C_PropHMDAvatar::m_hCloseCaption");
static_assert(offsetof(C_PropHMDAvatar, m_bLocalHMDPoseValid) == 0x9b4, "C_PropHMDAvatar::m_bLocalHMDPoseValid");
static_assert(offsetof(C_PropHMDAvatar, m_flLastZPos) == 0x9b8, "C_PropHMDAvatar::m_flLastZPos");
static_assert(sizeof(C_PropHMDAvatar) == 0x9c0, "C_PropHMDAvatar size");
