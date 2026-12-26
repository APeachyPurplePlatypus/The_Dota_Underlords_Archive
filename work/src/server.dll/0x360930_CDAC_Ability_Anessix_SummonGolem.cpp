// src: RTTI (.?AVCDAC_Ability_Anessix_SummonGolem@@ in server.dll:0x360930, 185 B)
//      server.dll:0x125e630 (gpGlobals), server.dll:0x12b5fc0 (g_pDACGameRules)
//      server.dll:0x3a5850 (think registration)
// Update summon golem ability think timer and clear dead golem reference.

#include <stddef.h>
#include <stdint.h>

struct AnessixGlobals {
    uint8_t m_aHead00[0x10];       // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque CGlobalVarsBase prefix
    float m_flCurTime;             // +0x10
    uint32_t m_nPad14;             // +0x14
    int32_t m_nTickCount;          // +0x18
    uint8_t m_aMid1c[0x0c];        // +0x1c..+0x28 // RULE-EXCEPTION: filler-member, opaque CGlobalVarsBase fields
    void (*m_pfnUpdate)(int32_t);  // +0x28
    bool m_bFlag30;                // +0x30
    bool m_bFlag31;                // +0x31

    float CurTime() {
        if (!m_bFlag31 && !m_bFlag30 && m_pfnUpdate) {
            m_pfnUpdate(1);
        }
        return m_flCurTime;
    }
};
extern AnessixGlobals* gpGlobals; // src: server.dll:0x125e630

struct AnessixGameRulesView {
    uint8_t m_aHead[0xb40]; // +0x00..+0xb40 // RULE-EXCEPTION: filler-member, opaque CDACGameRules prefix
    int32_t m_nEndTick;     // +0xb40
};
extern AnessixGameRulesView* g_pDACGameRules; // src: server.dll:0x12b5fc0

class GolemUnitView {
public:
    virtual void Slot00() = 0;
    virtual bool IsAlive(); // slot at +0x490
};

// Note: virtual table slot +0x490 is accessed directly via minimal interface stub
struct GolemNpcEntity {
    virtual bool IsAlive() = 0;
};

extern void AnessixSummonGolem_Callback(); // src: server.dll:0x2098dc
extern void ScheduleAbilityThink(
    void* pAbility,
    void (*pfnCallback)(),
    float flTime,
    uint32_t nHash,
    void* pContext); // src: server.dll:0x3a5850

class CDAC_Ability_Anessix_SummonGolem {
public:
    virtual void Placeholder() = 0; // slot 0 (real vtable at +0x738 invoked via helper)
    uint8_t m_aHead08[0x1b0];       // +0x08..+0x1b8 // RULE-EXCEPTION: filler-member, opaque CDAC_Ability prefix
    void (*m_pfnPreThink)(CDAC_Ability_Anessix_SummonGolem*); // +0x1b8
    uint8_t m_aMid1c0[0x3c0];       // +0x1c0..+0x580 // RULE-EXCEPTION: filler-member, opaque CDAC_Ability fields
    void* m_pGolem;                 // +0x580

    void OnSummonThink(); // src: server.dll:0x360930 (185 B)
};
static_assert(offsetof(CDAC_Ability_Anessix_SummonGolem, m_pfnPreThink) == 0x1b8, "m_pfnPreThink");
static_assert(offsetof(CDAC_Ability_Anessix_SummonGolem, m_pGolem) == 0x580, "m_pGolem");

// src: RTTI + disasm (server.dll:0x360930, 185 B)
void CDAC_Ability_Anessix_SummonGolem::OnSummonThink() {
    if (m_pfnPreThink) {
        m_pfnPreThink(this);
    }
    float flTime;
    if (!gpGlobals) {
        flTime = 0.0f;
    } else {
        flTime = gpGlobals->CurTime();
    }
    ScheduleAbilityThink(this, &AnessixSummonGolem_Callback, flTime, 0xa8d44694u, nullptr);
    if (gpGlobals->m_nTickCount >= g_pDACGameRules->m_nEndTick) {
        using FnEnd = void (*)(CDAC_Ability_Anessix_SummonGolem*);
        void* const* pVtbl = *reinterpret_cast<void* const* const*>(this);
        reinterpret_cast<FnEnd>(pVtbl[0x738 / 8])(this);
    }
    if (m_pGolem) {
        using FnAlive = bool (*)(void*);
        void* const* pVtbl = *reinterpret_cast<void* const* const*>(m_pGolem);
        if (!reinterpret_cast<FnAlive>(pVtbl[0x490 / 8])(m_pGolem)) {
            m_pGolem = nullptr;
        }
    }
}
