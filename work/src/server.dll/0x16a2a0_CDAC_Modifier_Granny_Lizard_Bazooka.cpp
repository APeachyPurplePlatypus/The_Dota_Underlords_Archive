// src: RTTI (.?AVCDAC_Modifier_Granny_Lizard_Bazooka@@ in server.dll:0x16a2a0, 286 B)
//      str "projectile_count", "projectile_fire_rate", "impact_radius", "min_range"
//      server.dll:0xbe0a50 (KeyValues::GetInt), server.dll:0xbe0910 (KeyValues::GetFloat)

#include "include/dac_modifier_events.h"

class KeyValues {
public:
    float GetFloat(const char* pKeyName, float flDefault); // src: server.dll:0xbe0910
    int GetInt(const char* pKeyName, int nDefault);        // src: server.dll:0xbe0a50
};

class CDAC_Modifier_Granny_Lizard_Bazooka : public CDAC_Modifier {
public:
    virtual void OnIntervalThink(); // guess: slot 67 (+0x218)
    virtual void OnCreated(KeyValues* pKV); // src: server.dll:0x16a2a0 (slot 68)

    uint8_t m_Opaque840[0x14];      // +0x840..+0x854 // RULE-EXCEPTION: filler-member, opaque modifier state before +0x854
    float m_flTimerA;               // +0x854 (guess name)
    float m_flTimerB;               // +0x858 (guess name)
    bool m_bFlag85C;                // +0x85c (guess name)
    uint8_t m_Opaque85D[0x1b];      // +0x85d..+0x878 // RULE-EXCEPTION: filler-member, opaque modifier state before +0x878
    int32_t m_nProjectileCount;     // +0x878 str "projectile_count"
    float m_flProjectileFireRate;   // +0x87c str "projectile_fire_rate"
    uint8_t m_Opaque880[0x10];      // +0x880..+0x890 // RULE-EXCEPTION: filler-member, opaque modifier state before +0x890
    int32_t m_nMinRange;            // +0x890 str "min_range"
    int32_t m_nImpactRadius;        // +0x894 str "impact_radius"
};
static_assert(offsetof(CDAC_Modifier_Granny_Lizard_Bazooka, m_nProjectileCount) == 0x878, "m_nProjectileCount");
static_assert(offsetof(CDAC_Modifier_Granny_Lizard_Bazooka, m_flProjectileFireRate) == 0x87c, "m_flProjectileFireRate");
static_assert(offsetof(CDAC_Modifier_Granny_Lizard_Bazooka, m_nMinRange) == 0x890, "m_nMinRange");
static_assert(offsetof(CDAC_Modifier_Granny_Lizard_Bazooka, m_nImpactRadius) == 0x894, "m_nImpactRadius");

struct CGrannyParentView {
    virtual ~CGrannyParentView() = 0;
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
    virtual void S53() = 0; virtual void S54() = 0; virtual void S55() = 0; virtual void S56() = 0;
    virtual void S57() = 0; virtual void S58() = 0; virtual void S59() = 0; virtual void S60() = 0;
    virtual void S61() = 0; virtual void S62() = 0; virtual void S63() = 0;
    virtual void GetVectors(Vector* pForward, Vector* pRight, Vector* pUp) const = 0; // slot 64 (+0x200)
};

// server.dll:0x16a2a0 (286 B)
void CDAC_Modifier_Granny_Lizard_Bazooka::OnCreated(KeyValues* pKV) {
    m_flTimerA = 0.0f;
    m_flTimerB = 0.0f;
    m_bFlag85C = false;
    Vector vecForward;
    reinterpret_cast<CGrannyParentView*>(GetModifierParent(this))->GetVectors(&vecForward, nullptr, nullptr);
    m_nProjectileCount = pKV->GetInt("projectile_count", 0);
    m_flProjectileFireRate = pKV->GetFloat("projectile_fire_rate", 0.0f);
    m_nImpactRadius = pKV->GetInt("impact_radius", 0);
    m_nMinRange = pKV->GetInt("min_range", 0);
    m_flThinkInterval = m_flProjectileFireRate;
    m_flThinkTimeAccumulator = 0.0f;
    OnIntervalThink();
}
