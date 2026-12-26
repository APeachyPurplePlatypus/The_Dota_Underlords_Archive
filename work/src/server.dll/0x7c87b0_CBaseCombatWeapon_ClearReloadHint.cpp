// src: RTTI (CBaseCombatWeapon), schema (m_hOwner +0x7a8, +0x854/+0x859), server.dll:0x7c87b0 (162 B)
#include <cstdint>

#include "include/w174_dac_entity_lookup.h"

extern void SendInstructorHint_98a2e0(void* pPlayer, const char* pszHint);

class CWeaponOwner_7c87b0 {
public:
    void** m_pVTable;

    void* GetHintRecipient() {
        typedef void* (*Fn)(CWeaponOwner_7c87b0*);
        return reinterpret_cast<Fn>(m_pVTable[0x4e0 / 8])(this);
    }
};

class CCombatWeaponHint_7c87b0 {
public:
    uint8_t m_aHead[0x7a8];
    CBaseHandle m_hOwner;        // +0x7a8
    uint8_t m_aMid[0x854 - 0x7ac];
    int32_t m_nReloadHintCount;  // +0x854
    uint8_t m_nLowAmmoHintShown; // +0x858
    bool m_bReloadHintShown;     // +0x859

    void ClearReloadHint();
};

void CCombatWeaponHint_7c87b0::ClearReloadHint() {
    CWeaponOwner_7c87b0* pOwner = reinterpret_cast<CWeaponOwner_7c87b0*>(GameEntityFromHandle(m_hOwner));
    void* pRecipient = pOwner != nullptr ? pOwner->GetHintRecipient() : nullptr;
    SendInstructorHint_98a2e0(pRecipient, "");
    --m_nReloadHintCount;
    m_bReloadHintShown = false;
}
