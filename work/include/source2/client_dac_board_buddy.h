#pragma once
// src: RTTI (.?AVC_DACBoardBuddy@@, .?AVC_DynamicProp@@ in client.dll)
//      schema (work/schemas/client.dll.json C_DACBoardBuddy, sizeof 2888, 4 fields)
// Canonical Source 2 C_DACBoardBuddy header (reads client_props.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_props.h"

struct CBoardBuddyAnimController {
    uint8_t m_Opaque00[0xe4]; // +0x00..+0xe4 // RULE-EXCEPTION: filler-member, opaque CBaseAnimController prefix before anim flag (+0xe4)
    bool m_bAnimFlag;         // +0xe4

    void OnAnimFlagChanged(); // src: client.dll:0x5f4f40
};
static_assert(offsetof(CBoardBuddyAnimController, m_bAnimFlag) == 0xe4, "CBoardBuddyAnimController::m_bAnimFlag");

struct CBoardBuddySkeletonInstance {
    uint8_t m_Opaque00[0x3c0];                    // +0x000..+0x3c0 // RULE-EXCEPTION: filler-member, opaque CSkeletonInstance prefix before anim controller (+0x3c0)
    CBoardBuddyAnimController* m_pAnimController; // +0x3c0
};
static_assert(offsetof(CBoardBuddySkeletonInstance, m_pAnimController) == 0x3c0, "CBoardBuddySkeletonInstance::m_pAnimController");

class IBoardBuddySceneNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08();
    virtual CBoardBuddySkeletonInstance* GetSkeleton(); // slot 9 (+0x48)

    void EnsureAbsTransform(); // src: client.dll:0x259a60

    uint8_t m_Opaque08[0x100]; // +0x008..+0x108 // RULE-EXCEPTION: filler-member, opaque CGameSceneNode prefix before m_vecAbsOrigin (+0x108)
    Vector m_vecAbsOrigin;     // +0x108
};
static_assert(offsetof(IBoardBuddySceneNode, m_vecAbsOrigin) == 0x108, "IBoardBuddySceneNode::m_vecAbsOrigin");

struct CBoardBuddyThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

extern CBoardBuddyThinkList g_BoardBuddyThinkList; // src: client.dll:0x10bda30

extern void BoardBuddy_DynamicPropSpawn(C_DynamicProp* pProp, CEntityKeyValues* pKV); // src: client.dll:0x6e3cb0
extern void BoardBuddy_DynamicPropOnDataChanged(C_DynamicProp* pProp, int32_t nType); // src: client.dll:0x603450
extern void BoardBuddy_ClientThinkThunk();                                            // src: client.dll:0x08fbfc

class C_DACBoardBuddy : public C_DynamicProp {
public:
    uint8_t m_OpaqueB18[0x10]; // +0x0b18..+0x0b28 // RULE-EXCEPTION: filler-member, opaque C_DACBoardBuddy state before m_vDesiredPos (+0xb28)
    Vector m_vDesiredPos;      // +0x0b28 (2856)
    float m_flLastUpdateTime;  // +0x0b34 (2868)
    const char* m_szModelName; // +0x0b38 (2872)
    bool m_bUpdateModel;       // +0x0b40 (2880)
    uint8_t m_nAlignB41[7];    // +0x0b41..+0x0b48

    void OnSpawn(CEntityKeyValues* pKV);    // src: client.dll:0x60ab20
    void OnDataChanged(int32_t nUpdateType);// src: client.dll:0x60b060
};
static_assert(offsetof(C_DACBoardBuddy, m_vDesiredPos) == 0xb28, "C_DACBoardBuddy::m_vDesiredPos");
static_assert(offsetof(C_DACBoardBuddy, m_szModelName) == 0xb38, "C_DACBoardBuddy::m_szModelName");
static_assert(offsetof(C_DACBoardBuddy, m_bUpdateModel) == 0xb40, "C_DACBoardBuddy::m_bUpdateModel");
static_assert(sizeof(C_DACBoardBuddy) == 2888, "C_DACBoardBuddy size");
