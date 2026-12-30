#pragma once
// The animation states of a unit on the client: C_DAC_NPC_AnimState and the states derived from it.
// src: RTTI .?AVC_DAC_NPC_AnimState@@ (vtable client.dll:0xe2aa98) and one vtable per state; the object sizes come from
//      the scalar deleting destructors 0x62b650 (0x10), 0x62ba90 (0x18), 0x62c770 (0x20).
// client_dac_npc_animstates.h declares three sibling states over a partial unit class: do not include both.
// guess: every method and member name.
#include <stddef.h>
#include <stdint.h>

#include "client_countdown_timer.h"
#include "client_dac_npc.h"
#include "networkvar.h"

class C_DAC_NPC_AnimState {
public:
    C_DAC_NPC_AnimState() = default;
    explicit C_DAC_NPC_AnimState(C_DAC_NPC* pNPC) : m_pNPC(pNPC) {}

    virtual ~C_DAC_NPC_AnimState() {}          // slot 0
    virtual C_DAC_NPC_AnimState* Update();     // slot 1: the state to go on with, null when this one is over
    virtual void OnEnter();                    // slot 2
    virtual void OnExit();                     // slot 3

    C_DAC_NPC* m_pNPC; // +0x08

protected:
    ISkeletonAnimationController* GetAnimationController() const {
        CSkeletonInstance* pSkeleton = m_pNPC->m_pGameSceneNode->GetSkeletonInstance();
        return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
    }
    CSkeletonAnimationController* GetAnimationControllerForUpdate() const {
        CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_pNPC->m_pGameSceneNode->GetSkeletonForAnim());
        return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
    }
    HSequence GetCurrentSequence() const {
        return GetAnimationController()->GetSequence();
    }
    void PlaySequence(HSequence hSequence) { GetAnimationControllerForUpdate()->SetSequence(hSequence, 1); }
    void PlayActivity(int32_t nActivity) {
        HSequence hSequence = m_pNPC->SelectActivity(nActivity);
        PlaySequence(hSequence);
    }
};
static_assert(sizeof(C_DAC_NPC_AnimState) == 0x10, "C_DAC_NPC_AnimState size");

// src: RTTI - client.dll:0xe2ab08
class C_DAC_NPC_AnimState_Idle : public C_DAC_NPC_AnimState {
public:
    using C_DAC_NPC_AnimState::C_DAC_NPC_AnimState;
    C_DAC_NPC_AnimState* Update() override; // client.dll:0x62d0b0
    void OnEnter() override;               // client.dll:0x62d040
};
static_assert(sizeof(C_DAC_NPC_AnimState_Idle) == 0x10, "idle state size");

class C_DAC_NPC_AnimState_ModifierActivity : public C_DAC_NPC_AnimState { // vtable 0xe2a980
public:
    C_DAC_NPC_AnimState* Update() override; // client.dll:0x62b9d0

    int32_t m_nActivity; // +0x10
};
static_assert(sizeof(C_DAC_NPC_AnimState_ModifierActivity) == 0x18, "C_DAC_NPC_AnimState_ModifierActivity size");

class C_DAC_NPC_AnimState_Moving : public C_DAC_NPC_AnimState { // vtable 0xe2a9b8
public:
    C_DAC_NPC_AnimState* Update() override; // client.dll:0x62bec0
};

class C_DAC_NPC_AnimState_Dead : public C_DAC_NPC_AnimState { // vtable 0xe2a948
public:
    C_DAC_NPC_AnimState* Update() override; // client.dll:0x62bc50

    float m_flSinkStartTime; // +0x10 negative until the death animation is over
};
static_assert(sizeof(C_DAC_NPC_AnimState_Dead) == 0x18, "C_DAC_NPC_AnimState_Dead size");

class C_DAC_NPC_AnimState_TeleportIn : public C_DAC_NPC_AnimState {
public:
    void OnEnter() override; // client.dll:0x62c7a0

    CountdownTimer m_VisibilityTimer; // +0x10
};
static_assert(sizeof(C_DAC_NPC_AnimState_TeleportIn) == 0x20, "C_DAC_NPC_AnimState_TeleportIn size");

class C_DAC_NPC_AnimState_TeleportOut : public C_DAC_NPC_AnimState { // vtable 0xe2ab40
public:
    using C_DAC_NPC_AnimState::C_DAC_NPC_AnimState;
    C_DAC_NPC_AnimState* Update() override; // client.dll:0x62ca10
    void OnEnter() override;                // client.dll:0x62c940

    CountdownTimer m_VisibilityTimer; // +0x10
};
static_assert(sizeof(C_DAC_NPC_AnimState_TeleportOut) == 0x20, "C_DAC_NPC_AnimState_TeleportOut size");

// src: RTTI - vtable 0xe2abe8, deleting destructor 0x62c770. Update (0x62c1c0) writes the three attack fields.
class C_DAC_NPC_AnimState_Attacking : public C_DAC_NPC_AnimState {
public:
    void OnExit() override; // client.dll:0x62c020

    float m_flLastAttackEndTime;
    int32_t m_nAttackLayer;
    int32_t m_nAttackActivity;
};
static_assert(sizeof(C_DAC_NPC_AnimState_Attacking) == 0x20, "attacking state size");

// src: RTTI .?AVC_DAC_NPC_AnimState_PostCombat_Celebration@@. The older partial declaration
// in client_dac_npc_celebration.h covers OnEnter separately.
class C_DAC_NPC_AnimState_PostCombat_Celebration : public C_DAC_NPC_AnimState {
public:
    C_DAC_NPC_AnimState* Update() override; // client.dll:0x62cce0
    void OnEnter() override;               // client.dll:0x62cae0

    float m_flStartTime; // +0x10
    bool m_bCelebrating; // +0x14
};
static_assert(sizeof(C_DAC_NPC_AnimState_PostCombat_Celebration) == 0x18, "Celebration size");
