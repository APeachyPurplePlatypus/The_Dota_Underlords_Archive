// src: RTTI (.?AVC_BaseCombatWeapon@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseCombatWeapon straight-line virtual methods:
//   AbortReload (0x7acbf0, 45 B), ShouldDraw (0x7c20c0, 46 B), ShouldDrawPickup (0x7c22d0, 47 B),
//   UpdateOnRemove (0x7c1ad0, 50 B), GetMuzzleAttachmentIndex_1stPerson (0x7a99f0, 51 B),
//   OnActiveWeaponChanged (0x7a9590, 56 B), HasAnyAmmo (0x7a9c40, 70 B),
//   ShouldDisplayAltFireHUDHint (0x7a8e00, 81 B), HasWeaponIdleTimeElapsed (0x7a8a20, 84 B),
//   GetAttachmentOverride (0x7ad610, 104 B, IAttachmentOverride slot 1 at +0x898),
//   PostDataUpdateMuzzleFlash (0x7c2850, 105 B), and MaintainIdealActivity (0x7aad80, 124 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_entities.h"

// client.dll:0x7acbf0 (45 B)
void C_BaseCombatWeapon::AbortReload() {
    SendWeaponAnim(6);
    if (m_bInReload) {
        m_bInReload = false;
    }
}

// client.dll:0x7c20c0 (46 B)
bool C_BaseCombatWeapon::ShouldDraw() {
    if (ShouldDrawBase()) {
        return m_iState == 2;
    }
    return false;
}

// client.dll:0x7c22d0 (47 B)
bool C_BaseCombatWeapon::ShouldDrawPickup() {
    if (GetWeaponFlags() < 0) {
        return false;
    }
    if (m_bJustRestored) {
        return false;
    }
    return true;
}

// client.dll:0x7c1ad0 (50 B)
void C_BaseCombatWeapon::UpdateOnRemove() {
    if (m_pWorldModelClone) {
        DestroyWorldModelClone(m_pWorldModelClone);
        m_pWorldModelClone = nullptr;
    }
    BaseUpdateOnRemove();
}

// client.dll:0x7a99f0 (51 B)
int C_BaseCombatWeapon::GetMuzzleAttachmentIndex_1stPerson() {
    if (m_nTracerAttachmentIndex == -2) {
        m_nTracerAttachmentIndex = LookupAttachment("muzzle");
    }
    return m_nTracerAttachmentIndex;
}

// client.dll:0x7a9590 (56 B)
int C_BaseCombatWeapon::OnActiveWeaponChanged(C_BaseCombatCharacter* pOwner) {
    int nNewState = (pOwner->GetActiveWeapon() == this) ? 2 : 1;
    if (m_iState != nNewState) {
        m_iState = nNewState;
    }
    return 1;
}

// client.dll:0x7a9c40 (70 B)
bool C_BaseCombatWeapon::HasAnyAmmo() {
    if (m_iPrimaryAmmoType < 0 && m_iSecondaryAmmoType < 0) {
        return true;
    }
    return HasPrimaryAmmo() || HasSecondaryAmmo();
}

// client.dll:0x7a8e00 (81 B)
bool C_BaseCombatWeapon::ShouldDisplayAltFireHUDHint() {
    if (m_iAltFireHudHintCount >= 1) {
        return false;
    }
    if (m_iSecondaryAmmoType >= 0 && HasSecondaryAmmo()) {
        return true;
    }
    if (m_iSecondaryAmmoType < 0 && HasPrimaryAmmo()) {
        return true;
    }
    return false;
}

// client.dll:0x7a8a20 (84 B)
bool C_BaseCombatWeapon::HasWeaponIdleTimeElapsed() {
    return ReadClientCurTime() > m_flTimeWeaponIdle;
}

// client.dll:0x7ad610 (104 B — IAttachmentOverride slot 1 on C_BaseCombatWeapon, +0x898 -> m_pWorldModelClone at +0x968 = +0xd0)
int C_BaseCombatWeapon::GetAttachmentOverride(bool bFlag, void* pArg, bool* pOutFlag) {
    if (m_pWorldModelClone) {
        m_pWorldModelClone->UpdateWorldModelClone();
        *pOutFlag = m_pWorldModelClone->GetAttachment(bFlag, pArg);
        return 0;
    }
    return 1;
}

// client.dll:0x7c2850 (105 B)
bool C_BaseCombatWeapon::PostDataUpdateMuzzleFlash() {
    BaseOnDataChanged();
    if ((m_pRenderComponent && m_pRenderComponent->m_bEnableRendering) || IsVisibleForMuzzleA() || IsVisibleForMuzzleB()) {
        if (m_nOldMuzzleFlashParity != m_nMuzzleFlashParity) {
            m_nOldMuzzleFlashParity = m_nMuzzleFlashParity;
            ProcessMuzzleFlashEvent();
        }
    }
    return true;
}

// client.dll:0x7aad80 (124 B)
void C_BaseCombatWeapon::MaintainIdealActivity() {
    if (m_Activity == 2 &&
        (m_IdealActivity != 2 || m_hIdealSequence.m_Index != static_cast<uint32_t>(GetSkeletonModelSequence())) &&
        IsSequenceFinished()) {
        SetActivity(static_cast<int>(m_IdealActivity));
    }
}
