// src: RTTI (.?AVCDAC_Modifier_Hobgen_AirStrike_DoT@@ in server.dll:0x393cf0, 471 B)
//      server.dll:0x125e630 (gpGlobals), server.dll:0x2b65f0 (ApplyModifierDamage / FUN_2b65f0)
//      schema CBaseEntity::GetMaxHealth (slot 164, +0x520)

#include "include/dac_modifier_events.h"

struct CHobgenDoTParentView {
    virtual ~CHobgenDoTParentView() = 0;
    // slot 164 (+0x520) = GetMaxHealth
    virtual void S1() = 0; virtual void S2() = 0; virtual void S3() = 0; virtual void S4() = 0;
    virtual void S5() = 0; virtual void S6() = 0; virtual void S7() = 0; virtual void S8() = 0;
    virtual void S9() = 0; virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0;
    virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0;
    virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0; virtual void S20() = 0;
    virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0; virtual void S24() = 0;
    virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0; virtual void S28() = 0;
    virtual void S29() = 0; virtual void S30() = 0; virtual void S31() = 0; virtual void S32() = 0;
    virtual void S33() = 0; virtual void S34() = 0; virtual void S35() = 0; virtual void S36() = 0;
    virtual void S37() = 0; virtual void S38() = 0; virtual void S39() = 0; virtual void S40() = 0;
    virtual void S41() = 0; virtual void S42() = 0; virtual void S43() = 0; virtual void S44() = 0;
    virtual void S45() = 0; virtual void S46() = 0; virtual void S47() = 0; virtual void S48() = 0;
    virtual void S49() = 0; virtual void S50() = 0; virtual void S51() = 0; virtual void S52() = 0;
    virtual void S53() = 0; virtual void S54() = 0; virtual void S56() = 0; virtual void S57() = 0;
    virtual void S58() = 0; virtual void S59() = 0; virtual void S60() = 0; virtual void S61() = 0;
    virtual void S62() = 0; virtual void S63() = 0; virtual void S64() = 0; virtual void S65() = 0;
    virtual void S66() = 0; virtual void S67() = 0; virtual void S68() = 0; virtual void S69() = 0;
    virtual void S70() = 0; virtual void S71() = 0; virtual void S72() = 0; virtual void S73() = 0;
    virtual void S74() = 0; virtual void S75() = 0; virtual void S76() = 0; virtual void S77() = 0;
    virtual void S78() = 0; virtual void S79() = 0; virtual void S80() = 0; virtual void S81() = 0;
    virtual void S82() = 0; virtual void S83() = 0; virtual void S84() = 0; virtual void S85() = 0;
    virtual void S86() = 0; virtual void S87() = 0; virtual void S88() = 0; virtual void S89() = 0;
    virtual void S90() = 0; virtual void S91() = 0; virtual void S92() = 0; virtual void S93() = 0;
    virtual void S94() = 0; virtual void S95() = 0; virtual void S96() = 0; virtual void S97() = 0;
    virtual void S98() = 0; virtual void S99() = 0; virtual void S100() = 0; virtual void S101() = 0;
    virtual void S102() = 0; virtual void S103() = 0; virtual void S104() = 0; virtual void S105() = 0;
    virtual void S106() = 0; virtual void S107() = 0; virtual void S108() = 0; virtual void S109() = 0;
    virtual void S110() = 0; virtual void S111() = 0; virtual void S112() = 0; virtual void S113() = 0;
    virtual void S114() = 0; virtual void S115() = 0; virtual void S116() = 0; virtual void S117() = 0;
    virtual void S118() = 0; virtual void S119() = 0; virtual void S120() = 0; virtual void S121() = 0;
    virtual void S122() = 0; virtual void S123() = 0; virtual void S124() = 0; virtual void S125() = 0;
    virtual void S126() = 0; virtual void S127() = 0; virtual void S128() = 0; virtual void S129() = 0;
    virtual void S130() = 0; virtual void S131() = 0; virtual void S132() = 0; virtual void S133() = 0;
    virtual void S134() = 0; virtual void S135() = 0; virtual void S136() = 0; virtual void S137() = 0;
    virtual void S138() = 0; virtual void S139() = 0; virtual void S140() = 0; virtual void S141() = 0;
    virtual void S142() = 0; virtual void S143() = 0; virtual void S144() = 0; virtual void S145() = 0;
    virtual void S146() = 0; virtual void S147() = 0; virtual void S148() = 0; virtual void S149() = 0;
    virtual void S150() = 0; virtual void S151() = 0; virtual void S152() = 0; virtual void S153() = 0;
    virtual void S154() = 0; virtual void S155() = 0; virtual void S156() = 0; virtual void S157() = 0;
    virtual void S158() = 0; virtual void S159() = 0; virtual void S160() = 0; virtual void S161() = 0;
    virtual void S162() = 0; virtual void S163() = 0; virtual void S164() = 0;
    virtual int32_t GetMaxHealth() const = 0; // slot 164 (+0x520)
};

class CDAC_Modifier_Hobgen_AirStrike_DoT : public CDAC_Modifier {
public:
    virtual void OnIntervalThink(); // src: server.dll:0x393cf0 (slot 67)

    int32_t m_nMaxHealthPct; // +0x840 (guess name)
};
static_assert(offsetof(CDAC_Modifier_Hobgen_AirStrike_DoT, m_nMaxHealthPct) == 0x840, "m_nMaxHealthPct");

// server.dll:0x393cf0 (471 B)
void CDAC_Modifier_Hobgen_AirStrike_DoT::OnIntervalThink() {
    int32_t nMaxHp = reinterpret_cast<const CHobgenDoTParentView*>(GetModifierParent(this))->GetMaxHealth();
    float flDamage = (static_cast<float>(m_nMaxHealthPct) * static_cast<float>(nMaxHp)) *
                     (gpGlobals->m_flTickInterval * 0.01f);
    CDAC_Ability* pAbility = GetModifierAbility(this);
    CDAC_NPC* pVictim = GetModifierParent(this);
    CDAC_NPC* pAttacker = GetModifierCaster(this);
    FUN_2b65f0(pAttacker, pVictim, pAbility, flDamage, 2, 0, 0);
}
