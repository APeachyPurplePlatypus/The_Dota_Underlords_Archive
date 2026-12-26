// src: RTTI CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_TargetBounce (vtable slot 93 = 0x2fcd10, 753 B);
//      str "modifier_stunned", "duration"; combat event StopGesture activity 0x5e4 (ACT_DOTA_FLAIL).
#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "include/dac_modifier_handles.h"
#include "source2/server_dac_combat_gesture.h"

class CDAC_Modifier_Assassin_Leap : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
    virtual void OnLeapFinished(); // slot 93, guess: name

    float m_flArcHeightScale;    // +0x840
    float m_flMotionTime;        // +0x844
    float m_flHorizontalElapsed; // +0x848
    float m_flVerticalElapsed;   // +0x84c
    bool m_bLeapState850;        // +0x850
    Vector m_vecStart;           // +0x854
    Vector m_vecVelocity;        // +0x860
    Vector m_vecTarget;          // +0x86c
    bool m_bLeapState878;        // +0x878
    bool m_bFaceMotion;          // +0x879
    bool m_bLeapState87a;        // +0x87a
    float m_flVerticalSpeed;     // +0x87c
};
static_assert(sizeof(CDAC_Modifier_Assassin_Leap) == 0x880, "CDAC_Modifier_Assassin_Leap size");

class CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_TargetBounce : public CDAC_Modifier_Assassin_Leap {
public:
    void OnLeapFinished() override; // slot 93, server.dll:0x2fcd10

    float m_flStunDuration; // +0x880 str "duration"
};
static_assert(offsetof(CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_TargetBounce, m_flStunDuration) == 0x880, "m_flStunDuration");

void CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_TargetBounce::OnLeapFinished()
{
    KeyValues kv("modifier_stunned");
    kv.SetFloat("duration", m_flStunDuration);
    GetModifierParent(this)->AddNewModifier(
        GetModifierCaster(this), GetSourceAbility(this), "modifier_stunned", &kv, false);
    RecordStopGesture(GetModifierParent(this), 0x5e4);
}
