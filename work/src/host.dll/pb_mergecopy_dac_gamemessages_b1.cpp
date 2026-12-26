// src: RTTI (protoc 3.5.1 dac_gamemessages.proto MergeFrom/CopyFrom batch 1)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gamemessages.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgClientConnectionStarted_GameConstants::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientConnectionStarted.GameConstants)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  player_experience_table_.Clear();
  unit_tier_chances_.Clear();
  loot_round_numbers_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(game_mode_settings_ != NULL);
    game_mode_settings_->Clear();
  }
  if (cached_has_bits & 254u) {
    ::memset(&experience_purchase_gold_cost_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&underlord_selection_round_) -
        reinterpret_cast<char*>(&experience_purchase_gold_cost_)) + sizeof(underlord_selection_round_));
  }
  if (cached_has_bits & 768u) {
    ::memset(&kill_multiplier_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&prestige_level_) -
        reinterpret_cast<char*>(&kill_multiplier_)) + sizeof(prestige_level_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientConnectionStarted_GameConstants::MergeFrom(const CMsgClientConnectionStarted_GameConstants& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientConnectionStarted.GameConstants)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  player_experience_table_.MergeFrom(from.player_experience_table_);
  unit_tier_chances_.MergeFrom(from.unit_tier_chances_);
  loot_round_numbers_.MergeFrom(from.loot_round_numbers_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_game_mode_settings()->::CMsgGameModeSettings::MergeFrom(from.game_mode_settings());
    }
    if (cached_has_bits & 0x00000002u) {
      experience_purchase_gold_cost_ = from.experience_purchase_gold_cost_;
    }
    if (cached_has_bits & 0x00000004u) {
      experience_purchase_amount_ = from.experience_purchase_amount_;
    }
    if (cached_has_bits & 0x00000008u) {
      max_interest_gold_ = from.max_interest_gold_;
    }
    if (cached_has_bits & 0x00000010u) {
      interest_gold_divisor_ = from.interest_gold_divisor_;
    }
    if (cached_has_bits & 0x00000020u) {
      win_matters_for_item_rewards_ = from.win_matters_for_item_rewards_;
    }
    if (cached_has_bits & 0x00000040u) {
      has_neutral_rounds_ = from.has_neutral_rounds_;
    }
    if (cached_has_bits & 0x00000080u) {
      underlord_selection_round_ = from.underlord_selection_round_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 768u) {
    if (cached_has_bits & 0x00000100u) {
      kill_multiplier_ = from.kill_multiplier_;
    }
    if (cached_has_bits & 0x00000200u) {
      prestige_level_ = from.prestige_level_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientConnectionStarted_GameConstants::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientConnectionStarted.GameConstants)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientConnectionStarted_GameConstants* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientConnectionStarted_GameConstants>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientConnectionStarted.GameConstants)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientConnectionStarted.GameConstants)
    MergeFrom(*source);
  }
}

void CMsgClientConnectionStarted_GameConstants::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientConnectionStarted.GameConstants)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientConnectionStarted_GameManager::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientConnectionStarted.GameManager)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  definition_set_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientConnectionStarted_GameManager::MergeFrom(const CMsgClientConnectionStarted_GameManager& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientConnectionStarted.GameManager)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_definition_set()) {
    set_definition_set(from.definition_set());
  }
}

void CMsgClientConnectionStarted_GameManager::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientConnectionStarted.GameManager)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientConnectionStarted_GameManager* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientConnectionStarted_GameManager>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientConnectionStarted.GameManager)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientConnectionStarted.GameManager)
    MergeFrom(*source);
  }
}

void CMsgClientConnectionStarted_GameManager::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientConnectionStarted.GameManager)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgCombatEvent::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&event_time_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&target_entindex_) -
        reinterpret_cast<char*>(&event_time_)) + sizeof(target_entindex_));
  }
  clear_details();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgCombatEvent::MergeFrom(const CMsgCombatEvent& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      event_time_ = from.event_time_;
    }
    if (cached_has_bits & 0x00000002u) {
      source_entindex_ = from.source_entindex_;
    }
    if (cached_has_bits & 0x00000004u) {
      target_entindex_ = from.target_entindex_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  switch (from.details_case()) {
    case kDetailsAttack: {
      mutable_details_attack()->::CMsgCombatEvent_Attack::MergeFrom(from.details_attack());
      break;
    }
    case kDetailsDamage: {
      mutable_details_damage()->::CMsgCombatEvent_Damage::MergeFrom(from.details_damage());
      break;
    }
    case kDetailsDeath: {
      mutable_details_death()->::CMsgCombatEvent_Death::MergeFrom(from.details_death());
      break;
    }
    case kDetailsStartAttack: {
      mutable_details_start_attack()->::CMsgCombatEvent_StartAttack::MergeFrom(from.details_start_attack());
      break;
    }
    case kDetailsSoundEvent: {
      mutable_details_sound_event()->::CMsgCombatEvent_SoundEvent::MergeFrom(from.details_sound_event());
      break;
    }
    case kDetailsParticleEvent: {
      mutable_details_particle_event()->::CUserMsg_ParticleManager::MergeFrom(from.details_particle_event());
      break;
    }
    case kDetailsModifierCreate: {
      mutable_details_modifier_create()->::CMsgCombatEvent_ModifierCreate::MergeFrom(from.details_modifier_create());
      break;
    }
    case kDetailsModifierDestroy: {
      mutable_details_modifier_destroy()->::CMsgCombatEvent_ModifierDestroy::MergeFrom(from.details_modifier_destroy());
      break;
    }
    case kDetailsStartGesture: {
      mutable_details_start_gesture()->::CMsgCombatEvent_StartGesture::MergeFrom(from.details_start_gesture());
      break;
    }
    case kDetailsCancelAttack: {
      mutable_details_cancel_attack()->::CMsgCombatEvent_CancelAttack::MergeFrom(from.details_cancel_attack());
      break;
    }
    case kDetailsCombatEnded: {
      mutable_details_combat_ended()->::CMsgCombatEvent_CombatEnded::MergeFrom(from.details_combat_ended());
      break;
    }
    case kDetailsAttackMissed: {
      mutable_details_attack_missed()->::CMsgCombatEvent_AttackMissed::MergeFrom(from.details_attack_missed());
      break;
    }
    case kDetailsAttackEvaded: {
      mutable_details_attack_evaded()->::CMsgCombatEvent_AttackEvaded::MergeFrom(from.details_attack_evaded());
      break;
    }
    case kDetailsAttackBlocked: {
      mutable_details_attack_blocked()->::CMsgCombatEvent_AttackBlocked::MergeFrom(from.details_attack_blocked());
      break;
    }
    case kDetailsResurrect: {
      mutable_details_resurrect()->::CMsgCombatEvent_Resurrect::MergeFrom(from.details_resurrect());
      break;
    }
    case kDetailsSpeechEvent: {
      mutable_details_speech_event()->::CMsgCombatEvent_SpeechEvent::MergeFrom(from.details_speech_event());
      break;
    }
    case kDetailsCastAbility: {
      mutable_details_cast_ability()->::CMsgCombatEvent_CastAbility::MergeFrom(from.details_cast_ability());
      break;
    }
    case kDetailsStopGesture: {
      mutable_details_stop_gesture()->::CMsgCombatEvent_StopGesture::MergeFrom(from.details_stop_gesture());
      break;
    }
    case DETAILS_NOT_SET: {
      break;
    }
  }
}

void CMsgCombatEvent::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgCombatHighlight::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatHighlight)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 63u) {
    ::memset(&highlight_type_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&magnitude_) -
        reinterpret_cast<char*>(&highlight_type_)) + sizeof(magnitude_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgCombatHighlight::MergeFrom(const CMsgCombatHighlight& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatHighlight)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 63u) {
    if (cached_has_bits & 0x00000001u) {
      highlight_type_ = from.highlight_type_;
    }
    if (cached_has_bits & 0x00000002u) {
      start_time_ = from.start_time_;
    }
    if (cached_has_bits & 0x00000004u) {
      finish_time_ = from.finish_time_;
    }
    if (cached_has_bits & 0x00000008u) {
      source_unit_idx_ = from.source_unit_idx_;
    }
    if (cached_has_bits & 0x00000010u) {
      target_unit_idx_ = from.target_unit_idx_;
    }
    if (cached_has_bits & 0x00000020u) {
      magnitude_ = from.magnitude_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgCombatHighlight::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatHighlight)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatHighlight* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatHighlight>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatHighlight)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatHighlight)
    MergeFrom(*source);
  }
}

void CMsgCombatHighlight::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatHighlight)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgCombatMetersSnapshot::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatMetersSnapshot)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  units_.Clear();
  snapshot_time_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgCombatMetersSnapshot::MergeFrom(const CMsgCombatMetersSnapshot& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatMetersSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  units_.MergeFrom(from.units_);
  if (from.has_snapshot_time()) {
    set_snapshot_time(from.snapshot_time());
  }
}

void CMsgCombatMetersSnapshot::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatMetersSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatMetersSnapshot* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatMetersSnapshot>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatMetersSnapshot)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatMetersSnapshot)
    MergeFrom(*source);
  }
}

void CMsgCombatMetersSnapshot::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatMetersSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgCombatSnapshot::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatSnapshot)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  units_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(debug_snapshot_ != NULL);
    debug_snapshot_->Clear();
  }
  snapshot_time_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgCombatSnapshot::MergeFrom(const CMsgCombatSnapshot& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  units_.MergeFrom(from.units_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_debug_snapshot()->::CMsgCombatDebugSnapshot::MergeFrom(from.debug_snapshot());
    }
    if (cached_has_bits & 0x00000002u) {
      snapshot_time_ = from.snapshot_time_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgCombatSnapshot::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatSnapshot* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatSnapshot>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatSnapshot)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatSnapshot)
    MergeFrom(*source);
  }
}

void CMsgCombatSnapshot::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgDuos_TeamCombatResult::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgDuos_TeamCombatResult)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 63u) {
    ::memset(&player_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&teammate_damage_result_) -
        reinterpret_cast<char*>(&player_slot_)) + sizeof(teammate_damage_result_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgDuos_TeamCombatResult::MergeFrom(const CMsgDuos_TeamCombatResult& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgDuos_TeamCombatResult)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 63u) {
    if (cached_has_bits & 0x00000001u) {
      player_slot_ = from.player_slot_;
    }
    if (cached_has_bits & 0x00000002u) {
      opponent_slot_ = from.opponent_slot_;
    }
    if (cached_has_bits & 0x00000004u) {
      damage_result_ = from.damage_result_;
    }
    if (cached_has_bits & 0x00000008u) {
      teammate_slot_ = from.teammate_slot_;
    }
    if (cached_has_bits & 0x00000010u) {
      teammate_opponent_slot_ = from.teammate_opponent_slot_;
    }
    if (cached_has_bits & 0x00000020u) {
      teammate_damage_result_ = from.teammate_damage_result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgDuos_TeamCombatResult::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgDuos_TeamCombatResult)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgDuos_TeamCombatResult* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgDuos_TeamCombatResult>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgDuos_TeamCombatResult)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgDuos_TeamCombatResult)
    MergeFrom(*source);
  }
}

void CMsgDuos_TeamCombatResult::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgDuos_TeamCombatResult)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGameModeState::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameModeState)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  clear_details();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGameModeState::MergeFrom(const CMsgGameModeState& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGameModeState)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  switch (from.details_case()) {
    case kDetailsNormal: {
      mutable_details_normal()->::CMsgGameModeState_Normal::MergeFrom(from.details_normal());
      break;
    }
    case kDetailsTurbo: {
      mutable_details_turbo()->::CMsgGameModeState_Turbo::MergeFrom(from.details_turbo());
      break;
    }
    case kDetailsDuos: {
      mutable_details_duos()->::CMsgGameModeState_Duos::MergeFrom(from.details_duos());
      break;
    }
    case kDetailsTechPrototypeA: {
      mutable_details_tech_prototype_a()->::CMsgGameModeState_TechPrototypeA::MergeFrom(from.details_tech_prototype_a());
      break;
    }
    case kDetailsSandbox: {
      mutable_details_sandbox()->::CMsgGameModeState_Sandbox::MergeFrom(from.details_sandbox());
      break;
    }
    case kDetailsPuzzle: {
      mutable_details_puzzle()->::CMsgGameModeState_Puzzle::MergeFrom(from.details_puzzle());
      break;
    }
    case kDetailsTutorial: {
      mutable_details_tutorial()->::CMsgGameModeState_Tutorial::MergeFrom(from.details_tutorial());
      break;
    }
    case kDetailsStreetfight: {
      mutable_details_streetfight()->::CMsgGameModeState_Streetfight::MergeFrom(from.details_streetfight());
      break;
    }
    case kDetailsDungeon: {
      mutable_details_dungeon()->::CMsgGameModeState_Dungeon::MergeFrom(from.details_dungeon());
      break;
    }
    case DETAILS_NOT_SET: {
      break;
    }
  }
}

void CMsgGameModeState::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGameModeState)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGameModeState* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGameModeState>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGameModeState)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGameModeState)
    MergeFrom(*source);
  }
}

void CMsgGameModeState::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameModeState)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGameModeState_Puzzle_ActiveRule::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameModeState_Puzzle.ActiveRule)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  constraints_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&rule_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&current_value_) -
        reinterpret_cast<char*>(&rule_)) + sizeof(current_value_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGameModeState_Puzzle_ActiveRule::MergeFrom(const CMsgGameModeState_Puzzle_ActiveRule& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGameModeState_Puzzle.ActiveRule)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  constraints_.MergeFrom(from.constraints_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      rule_ = from.rule_;
    }
    if (cached_has_bits & 0x00000002u) {
      satisfied_ = from.satisfied_;
    }
    if (cached_has_bits & 0x00000004u) {
      current_value_ = from.current_value_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGameModeState_Puzzle_ActiveRule::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGameModeState_Puzzle.ActiveRule)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGameModeState_Puzzle_ActiveRule* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGameModeState_Puzzle_ActiveRule>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGameModeState_Puzzle.ActiveRule)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGameModeState_Puzzle.ActiveRule)
    MergeFrom(*source);
  }
}

void CMsgGameModeState_Puzzle_ActiveRule::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameModeState_Puzzle.ActiveRule)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGameReplayActionMarker::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameReplayActionMarker)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  action_ = 1;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGameReplayActionMarker::MergeFrom(const CMsgGameReplayActionMarker& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGameReplayActionMarker)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_action()) {
    set_action(from.action());
  }
}

void CMsgGameReplayActionMarker::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGameReplayActionMarker)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGameReplayActionMarker* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGameReplayActionMarker>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGameReplayActionMarker)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGameReplayActionMarker)
    MergeFrom(*source);
  }
}

void CMsgGameReplayActionMarker::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameReplayActionMarker)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGameStateIntegrationBlock::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameStateIntegrationBlock)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  data_.Clear();
  id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGameStateIntegrationBlock::MergeFrom(const CMsgGameStateIntegrationBlock& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGameStateIntegrationBlock)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  data_.MergeFrom(from.data_);
  if (from.has_id()) {
    set_id(from.id());
  }
}

void CMsgGameStateIntegrationBlock::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGameStateIntegrationBlock)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGameStateIntegrationBlock* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGameStateIntegrationBlock>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGameStateIntegrationBlock)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGameStateIntegrationBlock)
    MergeFrom(*source);
  }
}

void CMsgGameStateIntegrationBlock::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameStateIntegrationBlock)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGameStateIntegrationData::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameStateIntegrationData)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(public_player_state_ != NULL);
      public_player_state_->Clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(private_player_state_ != NULL);
      private_player_state_->Clear();
    }
  }
  id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGameStateIntegrationData::MergeFrom(const CMsgGameStateIntegrationData& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGameStateIntegrationData)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_public_player_state()->::CMsgPublicPlayerState::MergeFrom(from.public_player_state());
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_private_player_state()->::CMsgPrivatePlayerState::MergeFrom(from.private_player_state());
    }
    if (cached_has_bits & 0x00000004u) {
      id_ = from.id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGameStateIntegrationData::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGameStateIntegrationData)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGameStateIntegrationData* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGameStateIntegrationData>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGameStateIntegrationData)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGameStateIntegrationData)
    MergeFrom(*source);
  }
}

void CMsgGameStateIntegrationData::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameStateIntegrationData)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGameStateIntegrationUpdate::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameStateIntegrationUpdate)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  block_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!auth_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*auth_.UnsafeRawStringPointer())->clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGameStateIntegrationUpdate::MergeFrom(const CMsgGameStateIntegrationUpdate& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGameStateIntegrationUpdate)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  block_.MergeFrom(from.block_);
  if (from.has_auth()) {
    set_has_auth();
    auth_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.auth_);
  }
}

void CMsgGameStateIntegrationUpdate::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGameStateIntegrationUpdate)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGameStateIntegrationUpdate* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGameStateIntegrationUpdate>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGameStateIntegrationUpdate)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGameStateIntegrationUpdate)
    MergeFrom(*source);
  }
}

void CMsgGameStateIntegrationUpdate::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameStateIntegrationUpdate)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgIndividualPostMatchStats::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgIndividualPostMatchStats)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  rounds_.Clear();
  events_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(individual_rank_update_ != NULL);
      individual_rank_update_->Clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(duos_rank_update_ != NULL);
      duos_rank_update_->Clear();
    }
    if (cached_has_bits & 0x00000004u) {
      GOOGLE_DCHECK(game_mode_settings_ != NULL);
      game_mode_settings_->Clear();
    }
  }
  if (cached_has_bits & 248u) {
    ::memset(&player_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&bot_difficulty_) -
        reinterpret_cast<char*>(&player_slot_)) + sizeof(bot_difficulty_));
  }
  if (cached_has_bits & 768u) {
    ::memset(&underlord_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&underlord_build_id_) -
        reinterpret_cast<char*>(&underlord_id_)) + sizeof(underlord_build_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgIndividualPostMatchStats::MergeFrom(const CMsgIndividualPostMatchStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgIndividualPostMatchStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  rounds_.MergeFrom(from.rounds_);
  events_.MergeFrom(from.events_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_individual_rank_update()->::CMsgIndividualPostMatchStats_RankUpdate::MergeFrom(from.individual_rank_update());
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_duos_rank_update()->::CMsgIndividualPostMatchStats_RankUpdate::MergeFrom(from.duos_rank_update());
    }
    if (cached_has_bits & 0x00000004u) {
      mutable_game_mode_settings()->::CMsgGameModeSettings::MergeFrom(from.game_mode_settings());
    }
    if (cached_has_bits & 0x00000008u) {
      player_slot_ = from.player_slot_;
    }
    if (cached_has_bits & 0x00000010u) {
      position_ = from.position_;
    }
    if (cached_has_bits & 0x00000020u) {
      game_mode_ = from.game_mode_;
    }
    if (cached_has_bits & 0x00000040u) {
      match_mode_ = from.match_mode_;
    }
    if (cached_has_bits & 0x00000080u) {
      bot_difficulty_ = from.bot_difficulty_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 768u) {
    if (cached_has_bits & 0x00000100u) {
      underlord_id_ = from.underlord_id_;
    }
    if (cached_has_bits & 0x00000200u) {
      underlord_build_id_ = from.underlord_build_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgIndividualPostMatchStats::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgIndividualPostMatchStats)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgIndividualPostMatchStats* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgIndividualPostMatchStats>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgIndividualPostMatchStats)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgIndividualPostMatchStats)
    MergeFrom(*source);
  }
}

void CMsgIndividualPostMatchStats::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgIndividualPostMatchStats)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgIndividualPostMatchStats_Challenge::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgIndividualPostMatchStats.Challenge)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&slot_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&claimed_) -
        reinterpret_cast<char*>(&slot_id_)) + sizeof(claimed_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgIndividualPostMatchStats_Challenge::MergeFrom(const CMsgIndividualPostMatchStats_Challenge& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgIndividualPostMatchStats.Challenge)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      slot_id_ = from.slot_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      sequence_id_ = from.sequence_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      progress_ = from.progress_;
    }
    if (cached_has_bits & 0x00000008u) {
      initial_progress_ = from.initial_progress_;
    }
    if (cached_has_bits & 0x00000010u) {
      claimed_ = from.claimed_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgIndividualPostMatchStats_Challenge::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgIndividualPostMatchStats.Challenge)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgIndividualPostMatchStats_Challenge* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgIndividualPostMatchStats_Challenge>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgIndividualPostMatchStats.Challenge)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgIndividualPostMatchStats.Challenge)
    MergeFrom(*source);
  }
}

void CMsgIndividualPostMatchStats_Challenge::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgIndividualPostMatchStats.Challenge)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgIndividualPostMatchStats_Currency::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgIndividualPostMatchStats.Currency)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&currency_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&amount_gained_) -
        reinterpret_cast<char*>(&currency_id_)) + sizeof(amount_gained_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgIndividualPostMatchStats_Currency::MergeFrom(const CMsgIndividualPostMatchStats_Currency& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgIndividualPostMatchStats.Currency)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      currency_id_ = from.currency_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      initial_amount_ = from.initial_amount_;
    }
    if (cached_has_bits & 0x00000004u) {
      amount_gained_ = from.amount_gained_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgIndividualPostMatchStats_Currency::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgIndividualPostMatchStats.Currency)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgIndividualPostMatchStats_Currency* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgIndividualPostMatchStats_Currency>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgIndividualPostMatchStats.Currency)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgIndividualPostMatchStats.Currency)
    MergeFrom(*source);
  }
}

void CMsgIndividualPostMatchStats_Currency::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgIndividualPostMatchStats.Currency)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgIndividualPostMatchStats_Event::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgIndividualPostMatchStats.Event)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  challenges_.Clear();
  currencies_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&event_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&event_tier_) -
        reinterpret_cast<char*>(&event_id_)) + sizeof(event_tier_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgIndividualPostMatchStats_Event::MergeFrom(const CMsgIndividualPostMatchStats_Event& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgIndividualPostMatchStats.Event)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  challenges_.MergeFrom(from.challenges_);
  currencies_.MergeFrom(from.currencies_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      event_id_ = from.event_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      event_owned_ = from.event_owned_;
    }
    if (cached_has_bits & 0x00000004u) {
      event_tier_ = from.event_tier_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgIndividualPostMatchStats_Event::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgIndividualPostMatchStats.Event)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgIndividualPostMatchStats_Event* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgIndividualPostMatchStats_Event>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgIndividualPostMatchStats.Event)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgIndividualPostMatchStats.Event)
    MergeFrom(*source);
  }
}

void CMsgIndividualPostMatchStats_Event::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgIndividualPostMatchStats.Event)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgIndividualPostMatchStats_Round::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgIndividualPostMatchStats.Round)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  units_.Clear();
  synergies_.Clear();
  items_.Clear();
  underlord_selected_talents_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 255u) {
    ::memset(&gold_spent_on_rerolls_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&gold_) -
        reinterpret_cast<char*>(&gold_spent_on_rerolls_)) + sizeof(gold_));
  }
  if (cached_has_bits & 65280u) {
    ::memset(&round_ranking_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&damage_dealt_to_player_) -
        reinterpret_cast<char*>(&round_ranking_)) + sizeof(damage_dealt_to_player_));
  }
  enemy_underlord_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgIndividualPostMatchStats_Round::MergeFrom(const CMsgIndividualPostMatchStats_Round& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgIndividualPostMatchStats.Round)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  units_.MergeFrom(from.units_);
  synergies_.MergeFrom(from.synergies_);
  items_.MergeFrom(from.items_);
  underlord_selected_talents_.MergeFrom(from.underlord_selected_talents_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      gold_spent_on_rerolls_ = from.gold_spent_on_rerolls_;
    }
    if (cached_has_bits & 0x00000002u) {
      gold_earned_ = from.gold_earned_;
    }
    if (cached_has_bits & 0x00000004u) {
      interest_gold_earned_ = from.interest_gold_earned_;
    }
    if (cached_has_bits & 0x00000008u) {
      streak_gold_earned_ = from.streak_gold_earned_;
    }
    if (cached_has_bits & 0x00000010u) {
      victory_ = from.victory_;
    }
    if (cached_has_bits & 0x00000020u) {
      xp_earned_ = from.xp_earned_;
    }
    if (cached_has_bits & 0x00000040u) {
      health_ = from.health_;
    }
    if (cached_has_bits & 0x00000080u) {
      gold_ = from.gold_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 65280u) {
    if (cached_has_bits & 0x00000100u) {
      round_ranking_ = from.round_ranking_;
    }
    if (cached_has_bits & 0x00000200u) {
      level_ = from.level_;
    }
    if (cached_has_bits & 0x00000400u) {
      enemy_player_slot_ = from.enemy_player_slot_;
    }
    if (cached_has_bits & 0x00000800u) {
      gold_spent_on_levels_ = from.gold_spent_on_levels_;
    }
    if (cached_has_bits & 0x00001000u) {
      gold_spent_on_units_ = from.gold_spent_on_units_;
    }
    if (cached_has_bits & 0x00002000u) {
      damage_dealt_to_units_ = from.damage_dealt_to_units_;
    }
    if (cached_has_bits & 0x00004000u) {
      victory_level_ = from.victory_level_;
    }
    if (cached_has_bits & 0x00008000u) {
      damage_dealt_to_player_ = from.damage_dealt_to_player_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 0x00010000u) {
    set_enemy_underlord(from.enemy_underlord());
  }
}

void CMsgIndividualPostMatchStats_Round::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgIndividualPostMatchStats.Round)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgIndividualPostMatchStats_Round* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgIndividualPostMatchStats_Round>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgIndividualPostMatchStats.Round)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgIndividualPostMatchStats.Round)
    MergeFrom(*source);
  }
}

void CMsgIndividualPostMatchStats_Round::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgIndividualPostMatchStats.Round)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgItemChangedOwner::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgItemChangedOwner)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&old_player_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&notification_id_) -
        reinterpret_cast<char*>(&old_player_slot_)) + sizeof(notification_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgItemChangedOwner::MergeFrom(const CMsgItemChangedOwner& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgItemChangedOwner)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      old_player_slot_ = from.old_player_slot_;
    }
    if (cached_has_bits & 0x00000002u) {
      new_player_slot_ = from.new_player_slot_;
    }
    if (cached_has_bits & 0x00000004u) {
      item_id_ = from.item_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      notification_id_ = from.notification_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgItemChangedOwner::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgItemChangedOwner)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgItemChangedOwner* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgItemChangedOwner>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgItemChangedOwner)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgItemChangedOwner)
    MergeFrom(*source);
  }
}

void CMsgItemChangedOwner::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgItemChangedOwner)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgItemSlot::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgItemSlot)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&slot_index_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&assigned_unit_entindex_) -
        reinterpret_cast<char*>(&slot_index_)) + sizeof(assigned_unit_entindex_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgItemSlot::MergeFrom(const CMsgItemSlot& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgItemSlot)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      slot_index_ = from.slot_index_;
    }
    if (cached_has_bits & 0x00000002u) {
      item_id_ = from.item_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      assigned_unit_entindex_ = from.assigned_unit_entindex_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgItemSlot::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgItemSlot)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgItemSlot* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgItemSlot>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgItemSlot)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgItemSlot)
    MergeFrom(*source);
  }
}

void CMsgItemSlot::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgItemSlot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgMapProp::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgMapProp)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&prop_idx_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&num_clicks_) -
        reinterpret_cast<char*>(&prop_idx_)) + sizeof(num_clicks_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgMapProp::MergeFrom(const CMsgMapProp& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgMapProp)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      prop_idx_ = from.prop_idx_;
    }
    if (cached_has_bits & 0x00000002u) {
      prop_state_ = from.prop_state_;
    }
    if (cached_has_bits & 0x00000004u) {
      num_clicks_ = from.num_clicks_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgMapProp::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgMapProp)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgMapProp* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgMapProp>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgMapProp)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgMapProp)
    MergeFrom(*source);
  }
}

void CMsgMapProp::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgMapProp)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgMatchState::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgMatchState)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  team_info_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!feature_controls_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*feature_controls_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(game_modifiers_ != NULL);
      game_modifiers_->Clear();
    }
  }
  if (cached_has_bits & 252u) {
    ::memset(&game_state_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&paused_state_time_remaining_) -
        reinterpret_cast<char*>(&game_state_)) + sizeof(paused_state_time_remaining_));
  }
  match_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgMatchState::MergeFrom(const CMsgMatchState& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgMatchState)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  team_info_.MergeFrom(from.team_info_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_feature_controls();
      feature_controls_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.feature_controls_);
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_game_modifiers()->::CMsgGameModifiers::MergeFrom(from.game_modifiers());
    }
    if (cached_has_bits & 0x00000004u) {
      game_state_ = from.game_state_;
    }
    if (cached_has_bits & 0x00000008u) {
      round_state_ = from.round_state_;
    }
    if (cached_has_bits & 0x00000010u) {
      round_number_ = from.round_number_;
    }
    if (cached_has_bits & 0x00000020u) {
      state_change_time_ = from.state_change_time_;
    }
    if (cached_has_bits & 0x00000040u) {
      state_duration_ = from.state_duration_;
    }
    if (cached_has_bits & 0x00000080u) {
      paused_state_time_remaining_ = from.paused_state_time_remaining_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 0x00000100u) {
    set_match_id(from.match_id());
  }
}

void CMsgMatchState::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgMatchState)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgMatchState* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgMatchState>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgMatchState)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgMatchState)
    MergeFrom(*source);
  }
}

void CMsgMatchState::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgMatchState)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgMatchState_TeamInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgMatchState.TeamInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!team_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*team_name_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&lobby_team_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&team_leaderboard_place_) -
        reinterpret_cast<char*>(&lobby_team_)) + sizeof(team_leaderboard_place_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgMatchState_TeamInfo::MergeFrom(const CMsgMatchState_TeamInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgMatchState.TeamInfo)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_team_name();
      team_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.team_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      lobby_team_ = from.lobby_team_;
    }
    if (cached_has_bits & 0x00000004u) {
      team_mmr_level_ = from.team_mmr_level_;
    }
    if (cached_has_bits & 0x00000008u) {
      team_leaderboard_place_ = from.team_leaderboard_place_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgMatchState_TeamInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgMatchState.TeamInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgMatchState_TeamInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgMatchState_TeamInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgMatchState.TeamInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgMatchState.TeamInfo)
    MergeFrom(*source);
  }
}

void CMsgMatchState_TeamInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgMatchState.TeamInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgModifierName::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgModifierName)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  modifier_list_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgModifierName::MergeFrom(const CMsgModifierName& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgModifierName)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  modifier_list_.MergeFrom(from.modifier_list_);
}

void CMsgModifierName::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgModifierName)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgModifierName* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgModifierName>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgModifierName)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgModifierName)
    MergeFrom(*source);
  }
}

void CMsgModifierName::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgModifierName)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgModifierName_Modifier::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgModifierName.Modifier)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!modifier_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*modifier_name_.UnsafeRawStringPointer())->clear();
  }
  modifier_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgModifierName_Modifier::MergeFrom(const CMsgModifierName_Modifier& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgModifierName.Modifier)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_modifier_name();
      modifier_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.modifier_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      modifier_id_ = from.modifier_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgModifierName_Modifier::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgModifierName.Modifier)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgModifierName_Modifier* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgModifierName_Modifier>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgModifierName.Modifier)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgModifierName.Modifier)
    MergeFrom(*source);
  }
}

void CMsgModifierName_Modifier::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgModifierName.Modifier)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
