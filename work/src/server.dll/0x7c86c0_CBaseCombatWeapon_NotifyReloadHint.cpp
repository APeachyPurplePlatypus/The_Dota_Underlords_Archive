// src: RTTI (CBaseCombatWeapon), str "valve_hint_reload" (0xefc350), schema (m_hOwner +0x7a8, +0x854/+0x859/+0x860), server.dll:0x7c86c0 (237 B)
#include <cstdint>

#include "include/w174_dac_entity_lookup.h"

extern void SendInstructorHint_98a2e0(void* pPlayer, const char* pszHint);

class CWeaponOwner_7c86c0
{
public:
    void** m_pVTable;

    void* GetHintRecipient()
    {
        typedef void* (*Fn)(CWeaponOwner_7c86c0*);
        return reinterpret_cast<Fn>(m_pVTable[0x4e0 / 8])(this);
    }
};

class CCombatWeaponHint_7c86c0
{
public:
    uint8_t m_aHead[0x7a8];
    CBaseHandle m_hOwner;       // +0x7a8
    uint8_t m_aMid[0x854 - 0x7ac];
    int32_t m_nReloadHintCount; // +0x854
    uint8_t m_nReserved858;     // +0x858
    bool m_bReloadHintShown;    // +0x859
    uint8_t m_aAlign[6];
    float m_flNextReloadHint;   // +0x860

    void NotifyReloadHint();
};

void CCombatWeaponHint_7c86c0::NotifyReloadHint()
{
    CWeaponOwner_7c86c0* pOwner = reinterpret_cast<CWeaponOwner_7c86c0*>(GameEntityFromHandle(m_hOwner));
    void* pRecipient = pOwner != nullptr ? pOwner->GetHintRecipient() : nullptr;
    SendInstructorHint_98a2e0(pRecipient, "valve_hint_reload");
    ++m_nReloadHintCount;
    CGlobalVarsBase* pGlobals = gpGlobals;
    m_bReloadHintShown = true;
    float flNow = !pGlobals ? 0.0f : pGlobals->GetCurTime();
    m_flNextReloadHint = flNow + 7.0f;
}
