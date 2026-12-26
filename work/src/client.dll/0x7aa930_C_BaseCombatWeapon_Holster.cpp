// src: public SDK game/shared/basecombatweapon_shared.cpp CBaseCombatWeapon::Holster; RTTI .?AVC_BaseCombatWeapon@@,
//      vtable client.dll:0xe66738 slot 294
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"
#include "../../include/source2/studio_sequence.h"

typedef void (CEntityInstance::*BASEPTR)(); // public SDK baseentity_shared.h
// src: client.dll:0x25ba60 (public SDK ThinkSet: function, time, context token; the fifth argument is unread here)
extern void EntityThinkSet(C_BaseEntity* pEntity, BASEPTR pfnThink, float flNextThinkTime, int nContextToken, void* pUnk);

enum { ACT_VM_HOLSTER = 0xb8 };
static const int HIDETHINK_CONTEXT = 0xd57fa13b; // string token of the context "HideThink"

static inline C_BaseEntity* GetOwnerEntityOf(const C_BaseCombatWeapon* pWeapon) {
    return GameEntityFromHandle(pWeapon->m_hOwner);
}

// public SDK C_BaseCombatWeapon::GetOwner; slot 154 returns the combat character
static inline C_BaseCombatCharacter* GetOwner(const C_BaseCombatWeapon* pWeapon) {
    C_BaseEntity* pEntity = GetOwnerEntityOf(pWeapon);
    return pEntity ? reinterpret_cast<C_BaseCombatCharacter*>(pEntity->IsVisiblePointTarget()) : nullptr;
}

template <class T>
static inline void SetNetworked(T& member, const T& value) {
    if (member != value)
        member = value;
}

static inline float SequenceDurationOf(C_BaseAnimating* pAnimating) {
    CSkeletonInstance* pSkeleton = pAnimating->m_pGameSceneNode->GetSkeletonInstance();
    ISkeletonAnimationController* pController = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
    return pController->SequenceDuration(pController->GetSequence());
}

// client.dll:0x7aa930 (695 B)
bool C_BaseCombatWeapon::Holster(C_BaseCombatWeapon* pSwitchingTo) {
    // cancel any reload in progress.
    SetNetworked(m_bInReload, false);
    SetNetworked(m_nQueuedAttack, 0);
    SetNetworked(m_flTimeAttackQueued, ReadClientCurTime());

    // kill any think functions
    EntityThinkSet(this, nullptr, 0.0f, 0, nullptr);

    // Send holster animation
    SetActivity(ACT_VM_HOLSTER);

    // Some weapon's don't have holster anims yet, so detect that
    float flSequenceDuration = 0.0f;
    if (m_Activity == ACT_VM_HOLSTER)
        flSequenceDuration = SequenceDurationOf(this);

    C_BaseCombatCharacter* pOwner = GetOwner(this);
    if (pOwner)
        SetNetworked(pOwner->m_flNextAttack, ReadClientCurTime() + flSequenceDuration);

    // If we don't have a holster anim, hide immediately to avoid timing issues
    if (!flSequenceDuration) {
        SetWeaponVisible(false);
    } else {
        // Hide the weapon when the holster animation's finished
        EntityThinkSet(this, static_cast<BASEPTR>(&C_BaseCombatWeapon::HideThink), ReadClientCurTime() + flSequenceDuration, HIDETHINK_CONTEXT, nullptr);
    }

    // if we were displaying a hud hint, squelch it.
    if (m_flHudHintMinDisplayTime && ReadClientCurTime() < m_flHudHintMinDisplayTime) {
        if (m_bAltFireHudHintDisplayed)
            RescindAltFireHudHint();
        if (m_bReloadHudHintDisplayed[0])
            RescindReloadHudHint();
    }
    return true;
}
