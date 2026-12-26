// src: server.dll DAC Combat Event Modifiers Wave 6 (2 non-LTCG funcs = 915 B):
//      0x383560 CDAC_Modifier_EnnoGrappleOut::OnDestroy (491 B, slot 71)
//      0x10e180 CDAC_Modifier_Clockwerk_BatteryAssault::OnCreated (424 B, slot 68)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src /Iwork/src/server.dll/include
#define GAME_DLL
#include "source2/dac_modifier.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_dac_particlemgr.h"
#include "source2/server_entities.h"
#include "source2/server_timers.h"

static inline int EntitySystemEntryIndexLocal(const CBaseHandle& h)
{
    if (!h.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

static inline CEntityIdentity* EntityListIdentityLocal(const CConcreteEntityListView* pList, const CBaseHandle& hEnt)
{
    if (hEnt.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int i = EntitySystemEntryIndexLocal(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity;
}

static inline CBaseEntity* LookupEntityLocal(const CBaseHandle& hEnt)
{
    CEntityIdentity* pIdentity = EntityListIdentityLocal(g_pEntityList, hEnt);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

static inline CDAC_NPC* ToDACNPCLocal(CBaseEntity* pEntity)
{
    if (pEntity == nullptr)
        return nullptr;
    if (pEntity->m_bIsDACNPC)
        return static_cast<CDAC_NPC*>(pEntity);
    return nullptr;
}

static inline CDAC_NPC* LookupModifierParentLocal(const CDAC_Modifier* pMod)
{
    return ToDACNPCLocal(LookupEntityLocal(pMod->m_hParent));
}

// ---- Out-of-line protobuf declarations matching dac_gamemessages.pb.h (server.dll:0x20dca0, 0x20b7a0, 0x20b8c0) ----
class CMsgCombatEvent;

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
    CMsgCombatEvent_StopGesture* mutable_details_stop_gesture();   // src: server.dll:0x20b7a0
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

// ---- 1. server.dll:0x383560 (491 B) ----
class CDAC_Modifier_EnnoGrappleOut : public CDAC_Modifier {
public:
    void OnDestroy() override; // src: server.dll:0x383560 (491 B, slot 71)
};

void CDAC_Modifier_EnnoGrappleOut::OnDestroy()
{
    {
        CDAC_NPC* pParent = LookupModifierParentLocal(this);
        CMsgCombatEvent* pEv = g_pDACGameRules->m_pRoundCombat->add_events();
        float flTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
        pEv->set_event_time(flTime - 10000.0f);
        pEv->set_source_entindex(pParent->m_nEntIndex);
        pEv->mutable_details_stop_gesture()->set_activity(0x6e1);
    }
    {
        CDAC_NPC* pParent = LookupModifierParentLocal(this);
        CMsgCombatEvent* pEv = g_pDACGameRules->m_pRoundCombat->add_events();
        float flTime = gpGlobals ? gpGlobals->GetCurTime() : 0.0f;
        pEv->set_event_time(flTime - 10000.0f);
        pEv->set_source_entindex(pParent->m_nEntIndex);
        pEv->mutable_details_stop_gesture()->set_activity(0x6e0);
    }
}

// ---- 2. server.dll:0x10e180 (424 B) ----
class CDAC_Modifier_Clockwerk_BatteryAssault : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x10e180 (424 B, slot 68)

    float m_flDamageTick;    // +0x840 str "damage_tick"
    int32_t m_nDamage;       // +0x844 str "damage"
    int32_t m_nRadiusCells;  // +0x848 str "radius_in_cells"
    float m_flStunDuration;  // +0x84c str "stun"
};
static_assert(offsetof(CDAC_Modifier_Clockwerk_BatteryAssault, m_flStunDuration) == 0x84c, "m_flStunDuration");

static inline void RecordStartGesture(CDAC_NPC* pUnit, uint32_t unActivity, float flFadeIn, float flFadeOut, int32_t nSlot, float flDuration)
{
    if (!g_pDACGameRules->m_pRoundCombat)
        return;
    CMsgCombatEvent* pEv = g_pDACGameRules->m_pRoundCombat->add_events();
    float flTime = gpGlobals ? gpGlobals->GetCurTime() : 0.0f;
    pEv->set_event_time(flTime - 10000.0f);
    pEv->set_source_entindex(pUnit->m_nEntIndex);
    CMsgCombatEvent_StartGesture* pGest = pEv->mutable_details_start_gesture();
    pGest->set_activity(unActivity);
    pGest->set_fade_in(flFadeIn);
    pGest->set_fade_out(flFadeOut);
    pGest->set_slot(nSlot);
    pGest->set_duration(flDuration);
}

void CDAC_Modifier_Clockwerk_BatteryAssault::OnCreated(KeyValues* pKV)
{
    m_flDamageTick = pKV->GetFloat("damage_tick", 0.0f);
    m_nDamage = pKV->GetInt("damage", 0);
    m_nRadiusCells = pKV->GetInt("radius_in_cells", 0);
    m_flStunDuration = pKV->GetFloat("stun", 0.0f);
    m_flThinkInterval = m_flDamageTick;
    m_flThinkTimeAccumulator = 0.0f;
    OnIntervalThink();

    RecordStartGesture(LookupModifierParentLocal(this), 0x60d, 0.2f, 0.2f, 9, 0.0f);
}
