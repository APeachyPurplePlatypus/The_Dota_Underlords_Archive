// src: RTTI (CBaseCombatWeapon vtable, server.dll:0x7cb100)
#include <stdint.h>

struct CServerGlobalVarsView {
    uint8_t m_aHeaderFields[0x10];
    float m_flCurTime;
    uint8_t m_aTimingFields[0x14];
    void (*m_pfnValidateCurTime)(int);
    bool m_bInSimulation;
    bool m_bDisableCurTimeValidation;

    float CurTime() const {
        if (!m_bDisableCurTimeValidation && !m_bInSimulation && m_pfnValidateCurTime) {
            m_pfnValidateCurTime(1);
        }
        return m_flCurTime;
    }
};

extern CServerGlobalVarsView* g_pServerGlobals;

static inline float GetServerCurTime() {
    CServerGlobalVarsView* pGlobals = g_pServerGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->CurTime();
}

class CBaseCombatWeapon {
public:
    void** m_pVTable;
    uint8_t m_aWeaponFields[0x7e4];
    float m_flNextIdleTime;    // +0x7ec
    uint8_t m_aWeaponTiming[0x10];
    int32_t m_nIdleState;      // +0x800
    uint8_t m_aWeaponFlags[0x1e];
    bool m_bIdleActive;        // +0x822

    void UpdateIdleState();
};

void CBaseCombatWeapon::UpdateIdleState() {
    if (m_bIdleActive) {
        typedef void (*FnV948)(CBaseCombatWeapon*);
        reinterpret_cast<FnV948>(m_pVTable[0x948 / 8])(this);
        m_nIdleState = 0;
        return;
    }

    if (GetServerCurTime() > m_flNextIdleTime) {
        typedef void (*FnVA48)(CBaseCombatWeapon*, int, float);
        reinterpret_cast<FnVA48>(m_pVTable[0xa48 / 8])(this, 0, 0.0f);
        m_flNextIdleTime = GetServerCurTime() + 0.5f;
    }

    m_bIdleActive = true;
}
