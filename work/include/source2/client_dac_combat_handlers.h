#pragma once
// The client's players of combat events: CDACCS_Combat (one fight) and CDACCS_CombatGlobal (events of the whole round).
// src: RTTI .?AVCDACCS_Combat@@ (vtable client.dll:0xe421b8) and .?AVCDACCS_CombatGlobal@@ (0xe41fd0), 18 slots each, one per member
//      of the oneof CMsgCombatEvent.details; the detail class of a slot follows from the message fields it reads.
// Slots 2, 3 and 5 are recorded in older sources with their own copies of the class.
#include <stddef.h>
#include <stdint.h>

#include "dac_gamemessages.pb.h"

#include "client_dac_npc.h"

// guess: struct and member names. src: read by every handler; m_flElapsed is compared with multiples of the tick interval.
template <typename Details>
struct DACCombatEventContext_t {
    C_DAC_NPC* m_pSource;             // +0x00 unit of CMsgCombatEvent::source_entindex
    C_DAC_NPC* m_pTarget;             // +0x08 unit of CMsgCombatEvent::target_entindex
    const CMsgCombatEvent* m_pEvent;  // +0x10
    const Details* m_pDetails;        // +0x18
    float m_flEventTime;              // +0x20
    float m_flElapsed;                // +0x24 time since the event when it is played late
    bool m_bUnk28;                    // +0x28 not read here
};
static_assert(offsetof(DACCombatEventContext_t<CMsgCombatEvent>, m_flElapsed) == 0x24, "DACCombatEventContext_t::m_flElapsed");

// guess: method names, after the message classes.
class CDACCS_Combat {
public:
    virtual void OnAttack(const DACCombatEventContext_t<CMsgCombatEvent_Attack>& context);                   // slot 0, client.dll:0x67bcf0
    virtual void OnDamage(const DACCombatEventContext_t<CMsgCombatEvent_Damage>& context);                   // slot 1, client.dll:0x67bd30
    virtual void OnAttackMissed(const DACCombatEventContext_t<CMsgCombatEvent_AttackMissed>& context);       // slot 2, client.dll:0x67c090
    virtual void OnAttackEvaded(const DACCombatEventContext_t<CMsgCombatEvent_AttackEvaded>& context);       // slot 3, client.dll:0x67c130
    virtual void OnAttackBlocked(const DACCombatEventContext_t<CMsgCombatEvent_AttackBlocked>& context);     // slot 4, empty
    virtual void OnDeath(const DACCombatEventContext_t<CMsgCombatEvent_Death>& context);                     // slot 5, client.dll:0x67c2c0
    virtual void OnStartAttack(const DACCombatEventContext_t<CMsgCombatEvent_StartAttack>& context);         // slot 6, client.dll:0x67c340
    virtual void OnCancelAttack(const DACCombatEventContext_t<CMsgCombatEvent_CancelAttack>& context);       // slot 7, client.dll:0x67c420
    virtual void OnSoundEvent(const DACCombatEventContext_t<CMsgCombatEvent_SoundEvent>& context);           // slot 8, client.dll:0x67c450
    virtual void OnParticleEvent(const DACCombatEventContext_t<CUserMsg_ParticleManager>& context);          // slot 9, client.dll:0x67ca50
    virtual void OnModifierCreate(const DACCombatEventContext_t<CMsgCombatEvent_ModifierCreate>& context);   // slot 10, client.dll:0x67cad0
    virtual void OnModifierDestroy(const DACCombatEventContext_t<CMsgCombatEvent_ModifierDestroy>& context); // slot 11, client.dll:0x67caf0
    virtual void OnStartGesture(const DACCombatEventContext_t<CMsgCombatEvent_StartGesture>& context);       // slot 12, client.dll:0x67cc40
    virtual void OnStopGesture(const DACCombatEventContext_t<CMsgCombatEvent_StopGesture>& context);         // slot 13, client.dll:0x67cca0
    virtual void OnResurrect(const DACCombatEventContext_t<CMsgCombatEvent_Resurrect>& context);             // slot 14, client.dll:0x67c1d0
    virtual void OnSpeechEvent(const DACCombatEventContext_t<CMsgCombatEvent_SpeechEvent>& context);         // slot 15, client.dll:0x67c890
    virtual void OnCastAbility(const DACCombatEventContext_t<CMsgCombatEvent_CastAbility>& context);         // slot 16, client.dll:0x67ce00
    virtual void OnCombatEnded(const DACCombatEventContext_t<CMsgCombatEvent_CombatEnded>& context);         // slot 17, client.dll:0x67e300
};
