// src: RTTI (CBaseCombatWeapon), schema (m_hOwner +0x7a8, +0x850/+0x858), server.dll:0x7c84a0 (162 B)
#include <cstdint>

#include "include/w174_dac_entity_lookup.h"

extern void SendInstructorHint_98a2e0(void* pPlayer, const char* pszHint);

class CWeaponOwner_7c84a0 {
public:
    void** m_pVTable;

    void* GetHintRecipient() {
        typedef void* (*Fn)(CWeaponOwner_7c84a0*);
        return reinterpret_cast<Fn>(m_pVTable[0x4e0 / 8])(this);
    }
};

class CCombatWeaponHint_7c84a0 {
public:
    uint8_t m_aHead[0x7a8];
    CBaseHandle m_hOwner;       // +0x7a8
    uint8_t m_aMid[0x850 - 0x7ac];
    int32_t m_nLowAmmoHintCount; // +0x850
    int32_t m_nReloadHintCount;  // +0x854
    bool m_bLowAmmoHintShown;    // +0x858

    void ClearLowAmmoHint();
};

void CCombatWeaponHint_7c84a0::ClearLowAmmoHint() {
    CWeaponOwner_7c84a0* pOwner = reinterpret_cast<CWeaponOwner_7c84a0*>(GameEntityFromHandle(m_hOwner));
    void* pRecipient = pOwner != nullptr ? pOwner->GetHintRecipient() : nullptr;
    SendInstructorHint_98a2e0(pRecipient, "");
    --m_nLowAmmoHintCount;
    m_bLowAmmoHintShown = false;
}
