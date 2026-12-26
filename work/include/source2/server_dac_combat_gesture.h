#pragma once
// src: dac_gamemessages.proto, combat-event views from server_dac_combat_events_wave6.cpp.
// Field views for recording gestures and sound events.
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_entities.h"
#include "source2/server_timers.h"

class CMsgCombatEvent;
class CUserMsg_ParticleManager;
class CMsgUnitPosition;

// src: dac_gamemessages.proto, CMsgCombatEvent_SoundEvent
class CMsgCombatEvent_SoundEvent : public ::google::protobuf::Message {
public:
    void set_soundevent_hash(uint32_t value)
    {
        _has_bits_[0] |= 2u;
        soundevent_hash_ = value;
    }
    void set_restrict_to_home_team(bool value)
    {
        _has_bits_[0] |= 4u;
        restrict_to_home_team_ = value;
    }

    ::google::protobuf::internal::InternalMetadataWithArena _internal_metadata_;
    ::google::protobuf::internal::HasBits<1> _has_bits_;
    mutable int _cached_size_;
    CMsgUnitPosition* position_;
    ::google::protobuf::uint32 soundevent_hash_;
    bool restrict_to_home_team_;
};
static_assert(offsetof(CMsgCombatEvent_SoundEvent, soundevent_hash_) == 0x20, "SoundEvent::soundevent_hash_");
static_assert(offsetof(CMsgCombatEvent_SoundEvent, restrict_to_home_team_) == 0x24, "SoundEvent::restrict_to_home_team_");

struct CMsgRepeatedPtrFieldView {
    void* m_pArena;
    int32_t m_nCurrentSize;
    int32_t m_nTotalSize;
    void* m_pRep;
};
static_assert(sizeof(CMsgRepeatedPtrFieldView) == 0x18, "CMsgRepeatedPtrFieldView size");

struct CMsgCombatEventRepeatedPtrField : public CMsgRepeatedPtrFieldView {
    CMsgCombatEvent* Add(); // src: server.dll:0x20dca0 (RepeatedPtrFieldBase::Add<CMsgCombatEvent>)
};

class CMsgCombatEvent_StopGesture : public ::google::protobuf::Message {
public:
    void set_activity(uint32_t value)
    {
        _has_bits_[0] |= 1u;
        activity_ = value;
    }

    ::google::protobuf::internal::InternalMetadataWithArena _internal_metadata_;
    ::google::protobuf::internal::HasBits<1> _has_bits_;
    mutable int _cached_size_;
    ::google::protobuf::uint32 activity_;
};
static_assert(offsetof(CMsgCombatEvent_StopGesture, _has_bits_) == 0x10, "StopGesture::_has_bits_");
static_assert(offsetof(CMsgCombatEvent_StopGesture, activity_) == 0x18, "StopGesture::activity_");

class CMsgCombatEvent_StartGesture : public ::google::protobuf::Message {
public:
    void set_activity(uint32_t value)
    {
        _has_bits_[0] |= 1u;
        activity_ = value;
    }
    void set_fade_in(float value)
    {
        _has_bits_[0] |= 2u;
        fade_in_ = value;
    }
    void set_fade_out(float value)
    {
        _has_bits_[0] |= 4u;
        fade_out_ = value;
    }
    void set_slot(int32_t value)
    {
        _has_bits_[0] |= 8u;
        slot_ = value;
    }
    void set_duration(float value)
    {
        _has_bits_[0] |= 16u;
        duration_ = value;
    }

    ::google::protobuf::internal::InternalMetadataWithArena _internal_metadata_;
    ::google::protobuf::internal::HasBits<1> _has_bits_;
    mutable int _cached_size_;
    ::google::protobuf::uint32 activity_;
    float fade_in_;
    float fade_out_;
    ::google::protobuf::int32 slot_;
    float duration_;
};
static_assert(offsetof(CMsgCombatEvent_StartGesture, _has_bits_) == 0x10, "StartGesture::_has_bits_");
static_assert(offsetof(CMsgCombatEvent_StartGesture, activity_) == 0x18, "StartGesture::activity_");
static_assert(offsetof(CMsgCombatEvent_StartGesture, duration_) == 0x28, "StartGesture::duration_");

class CMsgCombatEvent : public ::google::protobuf::Message {
public:
    void set_event_time(float value)
    {
        _has_bits_[0] |= 1u;
        event_time_ = value;
    }
    void set_source_entindex(uint32_t value)
    {
        _has_bits_[0] |= 2u;
        source_entindex_ = value;
    }
    CUserMsg_ParticleManager* mutable_details_particle_event(); // src: server.dll:0x20b630
    CMsgCombatEvent_SoundEvent* mutable_details_sound_event(); // src: server.dll:0x20bb10
    CMsgCombatEvent_StopGesture* mutable_details_stop_gesture(); // src: server.dll:0x20b7a0
    CMsgCombatEvent_StartGesture* mutable_details_start_gesture(); // src: server.dll:0x20b8c0

    ::google::protobuf::internal::InternalMetadataWithArena _internal_metadata_;
    ::google::protobuf::internal::HasBits<1> _has_bits_;
    mutable int _cached_size_;
    float event_time_;
    ::google::protobuf::uint32 source_entindex_;
};
static_assert(offsetof(CMsgCombatEvent, _has_bits_) == 0x10, "CMsgCombatEvent::_has_bits_");
static_assert(offsetof(CMsgCombatEvent, event_time_) == 0x18, "CMsgCombatEvent::event_time_");
static_assert(offsetof(CMsgCombatEvent, source_entindex_) == 0x1c, "CMsgCombatEvent::source_entindex_");

class CMsgRoundCombat : public ::google::protobuf::Message {
public:
    CMsgCombatEvent* add_events() { return events_.Add(); }

    ::google::protobuf::internal::InternalMetadataWithArena _internal_metadata_;
    ::google::protobuf::internal::HasBits<1> _has_bits_;
    mutable int _cached_size_;
    CMsgRepeatedPtrFieldView snapshots_;
    CMsgCombatEventRepeatedPtrField events_;
};
static_assert(offsetof(CMsgRoundCombat, events_) == 0x30, "CMsgRoundCombat::events_");

static inline void RecordStartGesture(CDAC_NPC* pUnit, uint32_t unActivity, float flFadeIn, float flFadeOut, int32_t nSlot, float flDuration)
{
    if (!g_pDACGameRules->m_pRoundCombat)
        return;
    CMsgCombatEvent* pEv = g_pDACGameRules->m_pRoundCombat->add_events();
    float flTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
    pEv->set_event_time(flTime - 10000.0f);
    pEv->set_source_entindex(pUnit->m_nEntIndex);
    CMsgCombatEvent_StartGesture* pGest = pEv->mutable_details_start_gesture();
    pGest->set_activity(unActivity);
    pGest->set_fade_in(flFadeIn);
    pGest->set_fade_out(flFadeOut);
    pGest->set_slot(nSlot);
    pGest->set_duration(flDuration);
}

// src: server.dll:0x16a3c0 (twice, without a test for a running round); guess: name.
static inline void RecordStopGesture(CDAC_NPC* pUnit, uint32_t unActivity)
{
    CMsgCombatEvent* pEv = g_pDACGameRules->m_pRoundCombat->add_events();
    float flTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
    pEv->set_event_time(flTime - 10000.0f);
    pEv->set_source_entindex(pUnit->m_nEntIndex);
    pEv->mutable_details_stop_gesture()->set_activity(unActivity);
}
