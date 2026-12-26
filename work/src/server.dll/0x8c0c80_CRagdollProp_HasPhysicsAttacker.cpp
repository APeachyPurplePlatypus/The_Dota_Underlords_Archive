// src: RTTI (.?AVCRagdollProp@@ in server.dll:0x8c0c80, 186 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h read-only.
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"

struct CServerGlobalVarsView {
    uint64_t m_nRealTimeFields[2];
    float m_flCurTime;                 // +0x10
    uint32_t m_nCurTimeAlign;
    uint64_t m_aTickFields[2];
    void (*m_pfnValidateCurTime)(int); // +0x28
    bool m_bInSimulation;              // +0x30
    bool m_bInFrame;                   // +0x31

    float CurTime() const {
        if (!m_bInFrame && !m_bInSimulation && m_pfnValidateCurTime) {
            m_pfnValidateCurTime(1);
        }
        return m_flCurTime;
    }
};
static_assert(offsetof(CServerGlobalVarsView, m_flCurTime) == 0x10, "m_flCurTime");
static_assert(offsetof(CServerGlobalVarsView, m_pfnValidateCurTime) == 0x28, "m_pfnValidateCurTime");
static_assert(offsetof(CServerGlobalVarsView, m_bInSimulation) == 0x30, "m_bInSimulation");
static_assert(offsetof(CServerGlobalVarsView, m_bInFrame) == 0x31, "m_bInFrame");

extern CServerGlobalVarsView* g_pServerGlobals;

class CRagdollPropAttacker : public CBaseEntity {
public:
    CBaseEntity* HasPhysicsAttacker(float flDt) const; // server.dll:0x8c0c80 (186 B)

    uint64_t m_aRagdollPrefix[(0x828 - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    uint32_t m_nAttackerAlign;
    CBaseHandle m_hPhysicsAttacker;     // +0x82c
    float m_flLastPhysicsInfluenceTime; // +0x830
};
static_assert(offsetof(CRagdollPropAttacker, m_hPhysicsAttacker) == 0x82c, "m_hPhysicsAttacker");
static_assert(offsetof(CRagdollPropAttacker, m_flLastPhysicsInfluenceTime) == 0x830, "m_flLastPhysicsInfluenceTime");

CBaseEntity* CRagdollPropAttacker::HasPhysicsAttacker(float flDt) const {
    CServerGlobalVarsView* pGlobals = g_pServerGlobals;
    float flNow = !pGlobals ? 0.0f : pGlobals->CurTime();
    if (flNow - flDt <= m_flLastPhysicsInfluenceTime) {
        return EntityFromHandle(m_hPhysicsAttacker);
    }
    return nullptr;
}
