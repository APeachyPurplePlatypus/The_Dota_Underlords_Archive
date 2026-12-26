// src: verbatim protoc 3.5.1 dac_gamemessages.pb.cc Clear/MergeFrom/CopyFrom (extern template RepeatedField<T>::MergeFrom)

#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>
#include <google/protobuf/wire_format.h>
#include "dac_gamemessages.pb.h"

namespace google { namespace protobuf {
extern template void RepeatedField< ::google::protobuf::uint64>::MergeFrom(const RepeatedField< ::google::protobuf::uint64>& other);
extern template void RepeatedField< ::google::protobuf::uint32>::MergeFrom(const RepeatedField< ::google::protobuf::uint32>& other);
extern template void RepeatedField< ::google::protobuf::int64>::MergeFrom(const RepeatedField< ::google::protobuf::int64>& other);
extern template void RepeatedField< ::google::protobuf::int32>::MergeFrom(const RepeatedField< ::google::protobuf::int32>& other);
extern template void RepeatedField<float>::MergeFrom(const RepeatedField<float>& other);
extern template void RepeatedField<double>::MergeFrom(const RepeatedField<double>& other);
extern template void RepeatedField<bool>::MergeFrom(const RepeatedField<bool>& other);
}}

void CMsgGameModeState_Puzzle::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameModeState_Puzzle)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  active_rules_.Clear();
  allowed_unit_def_indices_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&opponent_player_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&puzzle_id_) -
        reinterpret_cast<char*>(&opponent_player_slot_)) + sizeof(puzzle_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGameModeState_Puzzle::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGameModeState_Puzzle)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGameModeState_Puzzle* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGameModeState_Puzzle>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGameModeState_Puzzle)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGameModeState_Puzzle)
    MergeFrom(*source);
  }
}

void CMsgGameModeState_Puzzle::MergeFrom(const CMsgGameModeState_Puzzle& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGameModeState_Puzzle)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  active_rules_.MergeFrom(from.active_rules_);
  allowed_unit_def_indices_.MergeFrom(from.allowed_unit_def_indices_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      opponent_player_slot_ = from.opponent_player_slot_;
    }
    if (cached_has_bits & 0x00000002u) {
      active_rules_satisfied_ = from.active_rules_satisfied_;
    }
    if (cached_has_bits & 0x00000004u) {
      puzzle_id_ = from.puzzle_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGameModeState_Puzzle::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameModeState_Puzzle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGameModeState_Puzzle::CopyFrom(const CMsgGameModeState_Puzzle& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGameModeState_Puzzle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGameModeState_Tutorial::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameModeState_Tutorial)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!tutorial_state_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*tutorial_state_name_.UnsafeRawStringPointer())->clear();
  }
  opponent_player_slot_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGameModeState_Tutorial::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGameModeState_Tutorial)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGameModeState_Tutorial* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGameModeState_Tutorial>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGameModeState_Tutorial)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGameModeState_Tutorial)
    MergeFrom(*source);
  }
}

void CMsgGameModeState_Tutorial::MergeFrom(const CMsgGameModeState_Tutorial& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGameModeState_Tutorial)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_tutorial_state_name();
      tutorial_state_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.tutorial_state_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      opponent_player_slot_ = from.opponent_player_slot_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGameModeState_Tutorial::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameModeState_Tutorial)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGameModeState_Tutorial::CopyFrom(const CMsgGameModeState_Tutorial& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGameModeState_Tutorial)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGameModeState_Streetfight::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameModeState_Streetfight)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&streetfight_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&opponent_player_slot_) -
        reinterpret_cast<char*>(&streetfight_id_)) + sizeof(opponent_player_slot_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGameModeState_Streetfight::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGameModeState_Streetfight)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGameModeState_Streetfight* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGameModeState_Streetfight>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGameModeState_Streetfight)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGameModeState_Streetfight)
    MergeFrom(*source);
  }
}

void CMsgGameModeState_Streetfight::MergeFrom(const CMsgGameModeState_Streetfight& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGameModeState_Streetfight)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      streetfight_id_ = from.streetfight_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      opponent_player_slot_ = from.opponent_player_slot_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGameModeState_Streetfight::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameModeState_Streetfight)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGameModeState_Streetfight::CopyFrom(const CMsgGameModeState_Streetfight& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGameModeState_Streetfight)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void DungeonActionCard::Clear() {
// @@protoc_insertion_point(message_clear_start:DungeonActionCard)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  card_id_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void DungeonActionCard::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:DungeonActionCard)
  GOOGLE_DCHECK_NE(&from, this);
  const DungeonActionCard* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const DungeonActionCard>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:DungeonActionCard)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:DungeonActionCard)
    MergeFrom(*source);
  }
}

void DungeonActionCard::MergeFrom(const DungeonActionCard& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:DungeonActionCard)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_card_id()) {
    set_card_id(from.card_id());
  }
}

void DungeonActionCard::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:DungeonActionCard)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void DungeonActionCard::CopyFrom(const DungeonActionCard& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:DungeonActionCard)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGameModeState_Dungeon::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameModeState_Dungeon)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  next_room_types_.Clear();
  available_cards_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&dungeon_phase_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&current_room_type_) -
        reinterpret_cast<char*>(&dungeon_phase_)) + sizeof(current_room_type_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGameModeState_Dungeon::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGameModeState_Dungeon)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGameModeState_Dungeon* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGameModeState_Dungeon>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGameModeState_Dungeon)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGameModeState_Dungeon)
    MergeFrom(*source);
  }
}

void CMsgGameModeState_Dungeon::MergeFrom(const CMsgGameModeState_Dungeon& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGameModeState_Dungeon)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  next_room_types_.MergeFrom(from.next_room_types_);
  available_cards_.MergeFrom(from.available_cards_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      dungeon_phase_ = from.dungeon_phase_;
    }
    if (cached_has_bits & 0x00000002u) {
      current_room_type_ = from.current_room_type_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGameModeState_Dungeon::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameModeState_Dungeon)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGameModeState_Dungeon::CopyFrom(const CMsgGameModeState_Dungeon& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGameModeState_Dungeon)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGameModeState::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameModeState)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  clear_details();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgGameModeState::MergeFrom(const CMsgGameModeState& from) {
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

void CMsgGameModeState::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameModeState)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGameModeState::CopyFrom(const CMsgGameModeState& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGameModeState)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitPosition::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitPosition)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&x_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&z_) -
        reinterpret_cast<char*>(&x_)) + sizeof(z_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgUnitPosition::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitPosition)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitPosition* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitPosition>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitPosition)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitPosition)
    MergeFrom(*source);
  }
}

void CMsgUnitPosition::MergeFrom(const CMsgUnitPosition& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitPosition)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      x_ = from.x_;
    }
    if (cached_has_bits & 0x00000002u) {
      y_ = from.y_;
    }
    if (cached_has_bits & 0x00000004u) {
      z_ = from.z_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitPosition::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitPosition)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitPosition::CopyFrom(const CMsgUnitPosition& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgUnitPosition)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitPositionAndFacing::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitPositionAndFacing)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&x_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&yaw_) -
        reinterpret_cast<char*>(&x_)) + sizeof(yaw_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgUnitPositionAndFacing::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitPositionAndFacing)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitPositionAndFacing* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitPositionAndFacing>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitPositionAndFacing)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitPositionAndFacing)
    MergeFrom(*source);
  }
}

void CMsgUnitPositionAndFacing::MergeFrom(const CMsgUnitPositionAndFacing& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitPositionAndFacing)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      x_ = from.x_;
    }
    if (cached_has_bits & 0x00000002u) {
      y_ = from.y_;
    }
    if (cached_has_bits & 0x00000004u) {
      z_ = from.z_;
    }
    if (cached_has_bits & 0x00000008u) {
      yaw_ = from.yaw_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitPositionAndFacing::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitPositionAndFacing)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitPositionAndFacing::CopyFrom(const CMsgUnitPositionAndFacing& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgUnitPositionAndFacing)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitAbilityCooldown::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitAbilityCooldown)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&ability_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&cooldown_ratio_) -
        reinterpret_cast<char*>(&ability_id_)) + sizeof(cooldown_ratio_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgUnitAbilityCooldown::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitAbilityCooldown)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitAbilityCooldown* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitAbilityCooldown>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitAbilityCooldown)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitAbilityCooldown)
    MergeFrom(*source);
  }
}

void CMsgUnitAbilityCooldown::MergeFrom(const CMsgUnitAbilityCooldown& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitAbilityCooldown)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      ability_id_ = from.ability_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      cooldown_ratio_ = from.cooldown_ratio_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitAbilityCooldown::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitAbilityCooldown)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitAbilityCooldown::CopyFrom(const CMsgUnitAbilityCooldown& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgUnitAbilityCooldown)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitSnapshot::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitSnapshot)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  particle_attachment_names_.Clear();
  keywords_.Clear();
  ability_cooldowns_.Clear();
  abilities_enabled_.Clear();
  buff_status_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(position_ != NULL);
      position_->Clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(starting_position_ != NULL);
      starting_position_->Clear();
    }
  }
  if (cached_has_bits & 252u) {
    ::memset(&entindex_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&rank_) -
        reinterpret_cast<char*>(&entindex_)) + sizeof(rank_));
  }
  if (cached_has_bits & 65280u) {
    ::memset(&ai_state_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&armor_) -
        reinterpret_cast<char*>(&ai_state_)) + sizeof(armor_));
  }
  if (cached_has_bits & 16711680u) {
    ::memset(&underlord_power_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&is_summoned_) -
        reinterpret_cast<char*>(&underlord_power_)) + sizeof(is_summoned_));
  }
  if (cached_has_bits & 4278190080u) {
    ::memset(&full_update_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&can_be_sold_) -
        reinterpret_cast<char*>(&full_update_)) + sizeof(can_be_sold_));
  }
  cached_has_bits = _has_bits_[1];
  if (cached_has_bits & 7u) {
    ::memset(&recommended_for_placement_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&client_is_on_bench_) -
        reinterpret_cast<char*>(&recommended_for_placement_)) + sizeof(client_is_on_bench_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgUnitSnapshot::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitSnapshot* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitSnapshot>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitSnapshot)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitSnapshot)
    MergeFrom(*source);
  }
}

void CMsgUnitSnapshot::MergeFrom(const CMsgUnitSnapshot& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  particle_attachment_names_.MergeFrom(from.particle_attachment_names_);
  keywords_.MergeFrom(from.keywords_);
  ability_cooldowns_.MergeFrom(from.ability_cooldowns_);
  abilities_enabled_.MergeFrom(from.abilities_enabled_);
  buff_status_.MergeFrom(from.buff_status_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_position()->::CMsgUnitPositionAndFacing::MergeFrom(from.position());
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_starting_position()->::CMsgUnitPositionAndFacing::MergeFrom(from.starting_position());
    }
    if (cached_has_bits & 0x00000004u) {
      entindex_ = from.entindex_;
    }
    if (cached_has_bits & 0x00000008u) {
      unit_id_ = from.unit_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      team_number_ = from.team_number_;
    }
    if (cached_has_bits & 0x00000020u) {
      health_ = from.health_;
    }
    if (cached_has_bits & 0x00000040u) {
      mana_ = from.mana_;
    }
    if (cached_has_bits & 0x00000080u) {
      rank_ = from.rank_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 65280u) {
    if (cached_has_bits & 0x00000100u) {
      ai_state_ = from.ai_state_;
    }
    if (cached_has_bits & 0x00000200u) {
      cooldown_ratio_ = from.cooldown_ratio_;
    }
    if (cached_has_bits & 0x00000400u) {
      kill_count_ = from.kill_count_;
    }
    if (cached_has_bits & 0x00000800u) {
      kill_streak_ = from.kill_streak_;
    }
    if (cached_has_bits & 0x00001000u) {
      max_health_ = from.max_health_;
    }
    if (cached_has_bits & 0x00002000u) {
      summon_owner_entindex_ = from.summon_owner_entindex_;
    }
    if (cached_has_bits & 0x00004000u) {
      duel_bonus_damage_ = from.duel_bonus_damage_;
    }
    if (cached_has_bits & 0x00008000u) {
      armor_ = from.armor_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 16711680u) {
    if (cached_has_bits & 0x00010000u) {
      underlord_power_ = from.underlord_power_;
    }
    if (cached_has_bits & 0x00020000u) {
      status_label_ = from.status_label_;
    }
    if (cached_has_bits & 0x00040000u) {
      status_effect_index_ = from.status_effect_index_;
    }
    if (cached_has_bits & 0x00080000u) {
      attacks_per_second_ = from.attacks_per_second_;
    }
    if (cached_has_bits & 0x00100000u) {
      damage_min_ = from.damage_min_;
    }
    if (cached_has_bits & 0x00200000u) {
      damage_max_ = from.damage_max_;
    }
    if (cached_has_bits & 0x00400000u) {
      damage_bonus_ = from.damage_bonus_;
    }
    if (cached_has_bits & 0x00800000u) {
      is_summoned_ = from.is_summoned_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 4278190080u) {
    if (cached_has_bits & 0x01000000u) {
      full_update_ = from.full_update_;
    }
    if (cached_has_bits & 0x02000000u) {
      force_big_healthbar_ = from.force_big_healthbar_;
    }
    if (cached_has_bits & 0x04000000u) {
      can_move_to_bench_ = from.can_move_to_bench_;
    }
    if (cached_has_bits & 0x08000000u) {
      override_item_slot_ = from.override_item_slot_;
    }
    if (cached_has_bits & 0x10000000u) {
      range_bonus_ = from.range_bonus_;
    }
    if (cached_has_bits & 0x20000000u) {
      float_kill_count_ = from.float_kill_count_;
    }
    if (cached_has_bits & 0x40000000u) {
      cooldown_multiplier_ = from.cooldown_multiplier_;
    }
    if (cached_has_bits & 0x80000000u) {
      can_be_sold_ = from.can_be_sold_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  cached_has_bits = from._has_bits_[1];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      recommended_for_placement_ = from.recommended_for_placement_;
    }
    if (cached_has_bits & 0x00000002u) {
      client_synthesized_for_setup_ = from.client_synthesized_for_setup_;
    }
    if (cached_has_bits & 0x00000004u) {
      client_is_on_bench_ = from.client_is_on_bench_;
    }
    _has_bits_[1] |= cached_has_bits;
  }
}

void CMsgUnitSnapshot::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitSnapshot::CopyFrom(const CMsgUnitSnapshot& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgUnitSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitMeterDamageDealt::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitMeterDamageDealt)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&total_damage_dealt_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&item_damage_dealt_) -
        reinterpret_cast<char*>(&total_damage_dealt_)) + sizeof(item_damage_dealt_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgUnitMeterDamageDealt::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitMeterDamageDealt)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitMeterDamageDealt* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitMeterDamageDealt>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitMeterDamageDealt)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitMeterDamageDealt)
    MergeFrom(*source);
  }
}

void CMsgUnitMeterDamageDealt::MergeFrom(const CMsgUnitMeterDamageDealt& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitMeterDamageDealt)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      total_damage_dealt_ = from.total_damage_dealt_;
    }
    if (cached_has_bits & 0x00000002u) {
      spell_damage_dealt_ = from.spell_damage_dealt_;
    }
    if (cached_has_bits & 0x00000004u) {
      attack_damage_dealt_ = from.attack_damage_dealt_;
    }
    if (cached_has_bits & 0x00000008u) {
      item_damage_dealt_ = from.item_damage_dealt_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitMeterDamageDealt::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitMeterDamageDealt)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitMeterDamageDealt::CopyFrom(const CMsgUnitMeterDamageDealt& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgUnitMeterDamageDealt)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitMeterDetail::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitMeterDetail)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&value_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&id_) -
        reinterpret_cast<char*>(&value_)) + sizeof(id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgUnitMeterDetail::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitMeterDetail)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitMeterDetail* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitMeterDetail>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitMeterDetail)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitMeterDetail)
    MergeFrom(*source);
  }
}

void CMsgUnitMeterDetail::MergeFrom(const CMsgUnitMeterDetail& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitMeterDetail)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      value_ = from.value_;
    }
    if (cached_has_bits & 0x00000002u) {
      id_ = from.id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitMeterDetail::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitMeterDetail)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitMeterDetail::CopyFrom(const CMsgUnitMeterDetail& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgUnitMeterDetail)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitMeterDamageTaken::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitMeterDamageTaken)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&total_damage_taken_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&pure_damage_taken_) -
        reinterpret_cast<char*>(&total_damage_taken_)) + sizeof(pure_damage_taken_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgUnitMeterDamageTaken::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitMeterDamageTaken)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitMeterDamageTaken* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitMeterDamageTaken>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitMeterDamageTaken)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitMeterDamageTaken)
    MergeFrom(*source);
  }
}

void CMsgUnitMeterDamageTaken::MergeFrom(const CMsgUnitMeterDamageTaken& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitMeterDamageTaken)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      total_damage_taken_ = from.total_damage_taken_;
    }
    if (cached_has_bits & 0x00000002u) {
      physical_damage_taken_ = from.physical_damage_taken_;
    }
    if (cached_has_bits & 0x00000004u) {
      magical_damage_taken_ = from.magical_damage_taken_;
    }
    if (cached_has_bits & 0x00000008u) {
      pure_damage_taken_ = from.pure_damage_taken_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitMeterDamageTaken::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitMeterDamageTaken)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitMeterDamageTaken::CopyFrom(const CMsgUnitMeterDamageTaken& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgUnitMeterDamageTaken)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitMeterSnapshot::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitMeterSnapshot)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  damage_dealt_details_.Clear();
  healing_done_details_.Clear();
  damage_taken_details_.Clear();
  kills_details_.Clear();
  disable_done_details_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(damage_dealt_ != NULL);
      damage_dealt_->Clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(damage_taken_ != NULL);
      damage_taken_->Clear();
    }
  }
  if (cached_has_bits & 252u) {
    ::memset(&entindex_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&time_of_death_) -
        reinterpret_cast<char*>(&entindex_)) + sizeof(time_of_death_));
  }
  if (cached_has_bits & 1792u) {
    ::memset(&rank_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&disable_done_) -
        reinterpret_cast<char*>(&rank_)) + sizeof(disable_done_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgUnitMeterSnapshot::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitMeterSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitMeterSnapshot* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitMeterSnapshot>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitMeterSnapshot)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitMeterSnapshot)
    MergeFrom(*source);
  }
}

void CMsgUnitMeterSnapshot::MergeFrom(const CMsgUnitMeterSnapshot& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitMeterSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  damage_dealt_details_.MergeFrom(from.damage_dealt_details_);
  healing_done_details_.MergeFrom(from.healing_done_details_);
  damage_taken_details_.MergeFrom(from.damage_taken_details_);
  kills_details_.MergeFrom(from.kills_details_);
  disable_done_details_.MergeFrom(from.disable_done_details_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_damage_dealt()->::CMsgUnitMeterDamageDealt::MergeFrom(from.damage_dealt());
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_damage_taken()->::CMsgUnitMeterDamageTaken::MergeFrom(from.damage_taken());
    }
    if (cached_has_bits & 0x00000004u) {
      entindex_ = from.entindex_;
    }
    if (cached_has_bits & 0x00000008u) {
      unit_id_ = from.unit_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      team_number_ = from.team_number_;
    }
    if (cached_has_bits & 0x00000020u) {
      healing_done_ = from.healing_done_;
    }
    if (cached_has_bits & 0x00000040u) {
      kills_ = from.kills_;
    }
    if (cached_has_bits & 0x00000080u) {
      time_of_death_ = from.time_of_death_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 1792u) {
    if (cached_has_bits & 0x00000100u) {
      rank_ = from.rank_;
    }
    if (cached_has_bits & 0x00000200u) {
      globalindex_ = from.globalindex_;
    }
    if (cached_has_bits & 0x00000400u) {
      disable_done_ = from.disable_done_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitMeterSnapshot::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitMeterSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgUnitMeterSnapshot::CopyFrom(const CMsgUnitMeterSnapshot& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgUnitMeterSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatMetersSnapshot::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatMetersSnapshot)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  units_.Clear();
  snapshot_time_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgCombatMetersSnapshot::MergeFrom(const CMsgCombatMetersSnapshot& from) {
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

void CMsgCombatMetersSnapshot::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatMetersSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatMetersSnapshot::CopyFrom(const CMsgCombatMetersSnapshot& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatMetersSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatDebugSnapshot_PathfindingCell::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatDebugSnapshot.PathfindingCell)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&reserved_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&owner_entindex_) -
        reinterpret_cast<char*>(&reserved_)) + sizeof(owner_entindex_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatDebugSnapshot_PathfindingCell::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatDebugSnapshot.PathfindingCell)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatDebugSnapshot_PathfindingCell* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatDebugSnapshot_PathfindingCell>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatDebugSnapshot.PathfindingCell)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatDebugSnapshot.PathfindingCell)
    MergeFrom(*source);
  }
}

void CMsgCombatDebugSnapshot_PathfindingCell::MergeFrom(const CMsgCombatDebugSnapshot_PathfindingCell& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatDebugSnapshot.PathfindingCell)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      reserved_ = from.reserved_;
    }
    if (cached_has_bits & 0x00000002u) {
      owner_entindex_ = from.owner_entindex_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgCombatDebugSnapshot_PathfindingCell::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatDebugSnapshot.PathfindingCell)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatDebugSnapshot_PathfindingCell::CopyFrom(const CMsgCombatDebugSnapshot_PathfindingCell& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatDebugSnapshot.PathfindingCell)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatDebugSnapshot_ActivePath::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatDebugSnapshot.ActivePath)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  path_waypoints_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&owner_entindex_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&path_waypoint_index_) -
        reinterpret_cast<char*>(&owner_entindex_)) + sizeof(path_waypoint_index_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatDebugSnapshot_ActivePath::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatDebugSnapshot.ActivePath)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatDebugSnapshot_ActivePath* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatDebugSnapshot_ActivePath>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatDebugSnapshot.ActivePath)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatDebugSnapshot.ActivePath)
    MergeFrom(*source);
  }
}

void CMsgCombatDebugSnapshot_ActivePath::MergeFrom(const CMsgCombatDebugSnapshot_ActivePath& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatDebugSnapshot.ActivePath)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  path_waypoints_.MergeFrom(from.path_waypoints_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      owner_entindex_ = from.owner_entindex_;
    }
    if (cached_has_bits & 0x00000002u) {
      path_waypoint_index_ = from.path_waypoint_index_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgCombatDebugSnapshot_ActivePath::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatDebugSnapshot.ActivePath)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatDebugSnapshot_ActivePath::CopyFrom(const CMsgCombatDebugSnapshot_ActivePath& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatDebugSnapshot.ActivePath)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatDebugSnapshot::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatDebugSnapshot)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  pathfinding_cells_.Clear();
  active_paths_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatDebugSnapshot::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatDebugSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatDebugSnapshot* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatDebugSnapshot>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatDebugSnapshot)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatDebugSnapshot)
    MergeFrom(*source);
  }
}

void CMsgCombatDebugSnapshot::MergeFrom(const CMsgCombatDebugSnapshot& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatDebugSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  pathfinding_cells_.MergeFrom(from.pathfinding_cells_);
  active_paths_.MergeFrom(from.active_paths_);
}

void CMsgCombatDebugSnapshot::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatDebugSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatDebugSnapshot::CopyFrom(const CMsgCombatDebugSnapshot& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatDebugSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatSnapshot::Clear() {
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

void CMsgCombatSnapshot::MergeFrom(const CMsgCombatSnapshot& from) {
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

void CMsgCombatSnapshot::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatSnapshot::CopyFrom(const CMsgCombatSnapshot& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_Attack::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_Attack)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  attack_projectile_speed_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_Attack::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_Attack)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_Attack* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_Attack>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_Attack)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_Attack)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_Attack::MergeFrom(const CMsgCombatEvent_Attack& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_Attack)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_attack_projectile_speed()) {
    set_attack_projectile_speed(from.attack_projectile_speed());
  }
}

void CMsgCombatEvent_Attack::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_Attack)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_Attack::CopyFrom(const CMsgCombatEvent_Attack& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_Attack)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_Damage::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_Damage)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&damage_amount_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&is_critical_) -
        reinterpret_cast<char*>(&damage_amount_)) + sizeof(is_critical_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_Damage::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_Damage)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_Damage* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_Damage>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_Damage)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_Damage)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_Damage::MergeFrom(const CMsgCombatEvent_Damage& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_Damage)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      damage_amount_ = from.damage_amount_;
    }
    if (cached_has_bits & 0x00000002u) {
      is_critical_ = from.is_critical_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgCombatEvent_Damage::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_Damage)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_Damage::CopyFrom(const CMsgCombatEvent_Damage& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_Damage)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_AttackMissed::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_AttackMissed)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_AttackMissed::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_AttackMissed)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_AttackMissed* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_AttackMissed>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_AttackMissed)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_AttackMissed)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_AttackMissed::MergeFrom(const CMsgCombatEvent_AttackMissed& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_AttackMissed)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgCombatEvent_AttackMissed::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_AttackMissed)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_AttackMissed::CopyFrom(const CMsgCombatEvent_AttackMissed& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_AttackMissed)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_AttackEvaded::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_AttackEvaded)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_AttackEvaded::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_AttackEvaded)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_AttackEvaded* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_AttackEvaded>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_AttackEvaded)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_AttackEvaded)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_AttackEvaded::MergeFrom(const CMsgCombatEvent_AttackEvaded& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_AttackEvaded)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgCombatEvent_AttackEvaded::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_AttackEvaded)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_AttackEvaded::CopyFrom(const CMsgCombatEvent_AttackEvaded& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_AttackEvaded)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_AttackBlocked::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_AttackBlocked)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  block_amount_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_AttackBlocked::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_AttackBlocked)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_AttackBlocked* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_AttackBlocked>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_AttackBlocked)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_AttackBlocked)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_AttackBlocked::MergeFrom(const CMsgCombatEvent_AttackBlocked& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_AttackBlocked)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_block_amount()) {
    set_block_amount(from.block_amount());
  }
}

void CMsgCombatEvent_AttackBlocked::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_AttackBlocked)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_AttackBlocked::CopyFrom(const CMsgCombatEvent_AttackBlocked& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_AttackBlocked)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_Death::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_Death)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_Death::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_Death)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_Death* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_Death>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_Death)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_Death)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_Death::MergeFrom(const CMsgCombatEvent_Death& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_Death)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgCombatEvent_Death::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_Death)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_Death::CopyFrom(const CMsgCombatEvent_Death& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_Death)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_StartAttack::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_StartAttack)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  attack_speed_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_StartAttack::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_StartAttack)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_StartAttack* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_StartAttack>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_StartAttack)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_StartAttack)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_StartAttack::MergeFrom(const CMsgCombatEvent_StartAttack& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_StartAttack)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_attack_speed()) {
    set_attack_speed(from.attack_speed());
  }
}

void CMsgCombatEvent_StartAttack::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_StartAttack)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_StartAttack::CopyFrom(const CMsgCombatEvent_StartAttack& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_StartAttack)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_SoundEvent::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_SoundEvent)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(position_ != NULL);
    position_->Clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&soundevent_hash_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&restrict_to_home_team_) -
        reinterpret_cast<char*>(&soundevent_hash_)) + sizeof(restrict_to_home_team_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_SoundEvent::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_SoundEvent)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_SoundEvent* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_SoundEvent>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_SoundEvent)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_SoundEvent)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_SoundEvent::MergeFrom(const CMsgCombatEvent_SoundEvent& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_SoundEvent)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_position()->::CMsgUnitPosition::MergeFrom(from.position());
    }
    if (cached_has_bits & 0x00000002u) {
      soundevent_hash_ = from.soundevent_hash_;
    }
    if (cached_has_bits & 0x00000004u) {
      restrict_to_home_team_ = from.restrict_to_home_team_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgCombatEvent_SoundEvent::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_SoundEvent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_SoundEvent::CopyFrom(const CMsgCombatEvent_SoundEvent& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_SoundEvent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_SpeechEvent::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_SpeechEvent)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!vcd_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*vcd_name_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&restrict_to_home_team_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&priority_) -
        reinterpret_cast<char*>(&restrict_to_home_team_)) + sizeof(priority_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_SpeechEvent::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_SpeechEvent)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_SpeechEvent* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_SpeechEvent>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_SpeechEvent)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_SpeechEvent)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_SpeechEvent::MergeFrom(const CMsgCombatEvent_SpeechEvent& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_SpeechEvent)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_vcd_name();
      vcd_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.vcd_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      restrict_to_home_team_ = from.restrict_to_home_team_;
    }
    if (cached_has_bits & 0x00000004u) {
      priority_ = from.priority_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgCombatEvent_SpeechEvent::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_SpeechEvent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_SpeechEvent::CopyFrom(const CMsgCombatEvent_SpeechEvent& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_SpeechEvent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_ModifierCreate::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_ModifierCreate)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&modifier_entindex_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&synergy_level_) -
        reinterpret_cast<char*>(&modifier_entindex_)) + sizeof(synergy_level_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_ModifierCreate::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_ModifierCreate)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_ModifierCreate* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_ModifierCreate>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_ModifierCreate)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_ModifierCreate)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_ModifierCreate::MergeFrom(const CMsgCombatEvent_ModifierCreate& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_ModifierCreate)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      modifier_entindex_ = from.modifier_entindex_;
    }
    if (cached_has_bits & 0x00000002u) {
      modifier_id_ = from.modifier_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      duration_ = from.duration_;
    }
    if (cached_has_bits & 0x00000008u) {
      synergy_level_ = from.synergy_level_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgCombatEvent_ModifierCreate::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_ModifierCreate)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_ModifierCreate::CopyFrom(const CMsgCombatEvent_ModifierCreate& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_ModifierCreate)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_ModifierDestroy::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_ModifierDestroy)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  modifier_entindex_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_ModifierDestroy::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_ModifierDestroy)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_ModifierDestroy* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_ModifierDestroy>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_ModifierDestroy)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_ModifierDestroy)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_ModifierDestroy::MergeFrom(const CMsgCombatEvent_ModifierDestroy& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_ModifierDestroy)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_modifier_entindex()) {
    set_modifier_entindex(from.modifier_entindex());
  }
}

void CMsgCombatEvent_ModifierDestroy::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_ModifierDestroy)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_ModifierDestroy::CopyFrom(const CMsgCombatEvent_ModifierDestroy& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_ModifierDestroy)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_StartGesture::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_StartGesture)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&activity_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&duration_) -
        reinterpret_cast<char*>(&activity_)) + sizeof(duration_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_StartGesture::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_StartGesture)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_StartGesture* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_StartGesture>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_StartGesture)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_StartGesture)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_StartGesture::MergeFrom(const CMsgCombatEvent_StartGesture& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_StartGesture)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      activity_ = from.activity_;
    }
    if (cached_has_bits & 0x00000002u) {
      fade_in_ = from.fade_in_;
    }
    if (cached_has_bits & 0x00000004u) {
      fade_out_ = from.fade_out_;
    }
    if (cached_has_bits & 0x00000008u) {
      slot_ = from.slot_;
    }
    if (cached_has_bits & 0x00000010u) {
      duration_ = from.duration_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgCombatEvent_StartGesture::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_StartGesture)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_StartGesture::CopyFrom(const CMsgCombatEvent_StartGesture& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_StartGesture)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_StopGesture::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_StopGesture)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  activity_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_StopGesture::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_StopGesture)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_StopGesture* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_StopGesture>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_StopGesture)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_StopGesture)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_StopGesture::MergeFrom(const CMsgCombatEvent_StopGesture& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_StopGesture)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_activity()) {
    set_activity(from.activity());
  }
}

void CMsgCombatEvent_StopGesture::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_StopGesture)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_StopGesture::CopyFrom(const CMsgCombatEvent_StopGesture& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_StopGesture)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_CancelAttack::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_CancelAttack)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_CancelAttack::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_CancelAttack)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_CancelAttack* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_CancelAttack>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_CancelAttack)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_CancelAttack)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_CancelAttack::MergeFrom(const CMsgCombatEvent_CancelAttack& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_CancelAttack)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgCombatEvent_CancelAttack::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_CancelAttack)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_CancelAttack::CopyFrom(const CMsgCombatEvent_CancelAttack& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_CancelAttack)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_CombatEnded::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_CombatEnded)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  ran_out_of_time_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_CombatEnded::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_CombatEnded)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_CombatEnded* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_CombatEnded>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_CombatEnded)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_CombatEnded)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_CombatEnded::MergeFrom(const CMsgCombatEvent_CombatEnded& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_CombatEnded)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_ran_out_of_time()) {
    set_ran_out_of_time(from.ran_out_of_time());
  }
}

void CMsgCombatEvent_CombatEnded::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_CombatEnded)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_CombatEnded::CopyFrom(const CMsgCombatEvent_CombatEnded& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_CombatEnded)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_Resurrect::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_Resurrect)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_Resurrect::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_Resurrect)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_Resurrect* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_Resurrect>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_Resurrect)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_Resurrect)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_Resurrect::MergeFrom(const CMsgCombatEvent_Resurrect& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_Resurrect)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgCombatEvent_Resurrect::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_Resurrect)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_Resurrect::CopyFrom(const CMsgCombatEvent_Resurrect& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_Resurrect)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_CastAbility::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatEvent_CastAbility)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  ability_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgCombatEvent_CastAbility::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatEvent_CastAbility)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatEvent_CastAbility* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatEvent_CastAbility>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatEvent_CastAbility)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatEvent_CastAbility)
    MergeFrom(*source);
  }
}

void CMsgCombatEvent_CastAbility::MergeFrom(const CMsgCombatEvent_CastAbility& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatEvent_CastAbility)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_ability_id()) {
    set_ability_id(from.ability_id());
  }
}

void CMsgCombatEvent_CastAbility::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent_CastAbility)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent_CastAbility::CopyFrom(const CMsgCombatEvent_CastAbility& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent_CastAbility)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent::Clear() {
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

void CMsgCombatEvent::MergeFrom(const CMsgCombatEvent& from) {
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

void CMsgCombatEvent::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatEvent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatEvent::CopyFrom(const CMsgCombatEvent& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatEvent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatHighlight::Clear() {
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

void CMsgCombatHighlight::MergeFrom(const CMsgCombatHighlight& from) {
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

void CMsgCombatHighlight::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatHighlight)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgCombatHighlight::CopyFrom(const CMsgCombatHighlight& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgCombatHighlight)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgRoundCombat::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRoundCombat)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  snapshots_.Clear();
  events_.Clear();
  meter_snapshots_.Clear();
  combat_highlights_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 127u) {
    ::memset(&round_number_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&mirrored_) -
        reinterpret_cast<char*>(&round_number_)) + sizeof(mirrored_));
  }
  clear_opponent();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgRoundCombat::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRoundCombat)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRoundCombat* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRoundCombat>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRoundCombat)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRoundCombat)
    MergeFrom(*source);
  }
}

void CMsgRoundCombat::MergeFrom(const CMsgRoundCombat& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgRoundCombat)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  snapshots_.MergeFrom(from.snapshots_);
  events_.MergeFrom(from.events_);
  meter_snapshots_.MergeFrom(from.meter_snapshots_);
  combat_highlights_.MergeFrom(from.combat_highlights_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 127u) {
    if (cached_has_bits & 0x00000001u) {
      round_number_ = from.round_number_;
    }
    if (cached_has_bits & 0x00000002u) {
      combat_duration_ = from.combat_duration_;
    }
    if (cached_has_bits & 0x00000004u) {
      combat_intro_duration_ = from.combat_intro_duration_;
    }
    if (cached_has_bits & 0x00000008u) {
      added_time_before_results_ = from.added_time_before_results_;
    }
    if (cached_has_bits & 0x00000010u) {
      result_ = from.result_;
    }
    if (cached_has_bits & 0x00000020u) {
      player_player_slot_ = from.player_player_slot_;
    }
    if (cached_has_bits & 0x00000040u) {
      mirrored_ = from.mirrored_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  switch (from.opponent_case()) {
    case kOpponentPlayerSlot: {
      set_opponent_player_slot(from.opponent_player_slot());
      break;
    }
    case kOpponentNeutralWave: {
      set_opponent_neutral_wave(from.opponent_neutral_wave());
      break;
    }
    case OPPONENT_NOT_SET: {
      break;
    }
  }
}

void CMsgRoundCombat::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRoundCombat)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgRoundCombat::CopyFrom(const CMsgRoundCombat& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgRoundCombat)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgBattle::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgBattle)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  combats_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(global_ != NULL);
    global_->Clear();
  }
  round_number_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgBattle::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgBattle)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgBattle* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgBattle>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgBattle)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgBattle)
    MergeFrom(*source);
  }
}

void CMsgBattle::MergeFrom(const CMsgBattle& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgBattle)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  combats_.MergeFrom(from.combats_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_global()->::CMsgRoundCombatGlobal::MergeFrom(from.global());
    }
    if (cached_has_bits & 0x00000002u) {
      round_number_ = from.round_number_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgBattle::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgBattle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgBattle::CopyFrom(const CMsgBattle& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgBattle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgRoundCombatGlobal_EventList::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRoundCombatGlobal.EventList)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  events_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgRoundCombatGlobal_EventList::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRoundCombatGlobal.EventList)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRoundCombatGlobal_EventList* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRoundCombatGlobal_EventList>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRoundCombatGlobal.EventList)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRoundCombatGlobal.EventList)
    MergeFrom(*source);
  }
}

void CMsgRoundCombatGlobal_EventList::MergeFrom(const CMsgRoundCombatGlobal_EventList& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgRoundCombatGlobal.EventList)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  events_.MergeFrom(from.events_);
}

void CMsgRoundCombatGlobal_EventList::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRoundCombatGlobal.EventList)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgRoundCombatGlobal_EventList::CopyFrom(const CMsgRoundCombatGlobal_EventList& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgRoundCombatGlobal.EventList)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(value_ != NULL);
    value_->Clear();
  }
  key_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
    MergeFrom(*source);
  }
}

void CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry::MergeFrom(const CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_value()->::CMsgRoundCombatGlobal_EventList::MergeFrom(from.value());
    }
    if (cached_has_bits & 0x00000002u) {
      key_ = from.key_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry::CopyFrom(const CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgRoundCombatGlobal::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRoundCombatGlobal)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  combat_player_slot_to_events_.Clear();
  round_number_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgRoundCombatGlobal::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRoundCombatGlobal)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRoundCombatGlobal* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRoundCombatGlobal>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRoundCombatGlobal)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRoundCombatGlobal)
    MergeFrom(*source);
  }
}

void CMsgRoundCombatGlobal::MergeFrom(const CMsgRoundCombatGlobal& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgRoundCombatGlobal)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  combat_player_slot_to_events_.MergeFrom(from.combat_player_slot_to_events_);
  if (from.has_round_number()) {
    set_round_number(from.round_number());
  }
}

void CMsgRoundCombatGlobal::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRoundCombatGlobal)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgRoundCombatGlobal::CopyFrom(const CMsgRoundCombatGlobal& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgRoundCombatGlobal)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientServerHeader::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientServerHeader)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!payload_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*payload_.UnsafeRawStringPointer())->clear();
    }
    msg_id_ = 2;
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientServerHeader::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientServerHeader)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientServerHeader* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientServerHeader>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientServerHeader)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientServerHeader)
    MergeFrom(*source);
  }
}

void CMsgClientServerHeader::MergeFrom(const CMsgClientServerHeader& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientServerHeader)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_payload();
      payload_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.payload_);
    }
    if (cached_has_bits & 0x00000002u) {
      msg_id_ = from.msg_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientServerHeader::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientServerHeader)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientServerHeader::CopyFrom(const CMsgClientServerHeader& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientServerHeader)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgNetBufferContents::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgNetBufferContents)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!payload_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*payload_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 254u) {
    ::memset(&unpacked_state_size_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&net_buffer_id_) -
        reinterpret_cast<char*>(&unpacked_state_size_)) + sizeof(net_buffer_id_));
  }
  server_time_ms_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgNetBufferContents::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgNetBufferContents)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgNetBufferContents* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgNetBufferContents>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgNetBufferContents)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgNetBufferContents)
    MergeFrom(*source);
  }
}

void CMsgNetBufferContents::MergeFrom(const CMsgNetBufferContents& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgNetBufferContents)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_payload();
      payload_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.payload_);
    }
    if (cached_has_bits & 0x00000002u) {
      unpacked_state_size_ = from.unpacked_state_size_;
    }
    if (cached_has_bits & 0x00000004u) {
      net_buffer_type_ = from.net_buffer_type_;
    }
    if (cached_has_bits & 0x00000008u) {
      is_diff_ = from.is_diff_;
    }
    if (cached_has_bits & 0x00000010u) {
      is_last_ = from.is_last_;
    }
    if (cached_has_bits & 0x00000020u) {
      is_result_compressed_ = from.is_result_compressed_;
    }
    if (cached_has_bits & 0x00000040u) {
      is_update_compressed_ = from.is_update_compressed_;
    }
    if (cached_has_bits & 0x00000080u) {
      net_buffer_id_ = from.net_buffer_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 0x00000100u) {
    set_server_time_ms(from.server_time_ms());
  }
}

void CMsgNetBufferContents::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgNetBufferContents)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgNetBufferContents::CopyFrom(const CMsgNetBufferContents& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgNetBufferContents)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgNetBufferRemoved::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgNetBufferRemoved)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&net_buffer_type_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&net_buffer_id_) -
        reinterpret_cast<char*>(&net_buffer_type_)) + sizeof(net_buffer_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgNetBufferRemoved::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgNetBufferRemoved)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgNetBufferRemoved* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgNetBufferRemoved>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgNetBufferRemoved)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgNetBufferRemoved)
    MergeFrom(*source);
  }
}

void CMsgNetBufferRemoved::MergeFrom(const CMsgNetBufferRemoved& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgNetBufferRemoved)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      net_buffer_type_ = from.net_buffer_type_;
    }
    if (cached_has_bits & 0x00000002u) {
      net_buffer_id_ = from.net_buffer_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgNetBufferRemoved::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgNetBufferRemoved)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgNetBufferRemoved::CopyFrom(const CMsgNetBufferRemoved& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgNetBufferRemoved)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientConnectionStarted_GameConstants_UnitChances::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientConnectionStarted.GameConstants.UnitChances)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  chance_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientConnectionStarted_GameConstants_UnitChances::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientConnectionStarted.GameConstants.UnitChances)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientConnectionStarted_GameConstants_UnitChances* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientConnectionStarted_GameConstants_UnitChances>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientConnectionStarted.GameConstants.UnitChances)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientConnectionStarted.GameConstants.UnitChances)
    MergeFrom(*source);
  }
}

void CMsgClientConnectionStarted_GameConstants_UnitChances::MergeFrom(const CMsgClientConnectionStarted_GameConstants_UnitChances& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientConnectionStarted.GameConstants.UnitChances)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  chance_.MergeFrom(from.chance_);
}

void CMsgClientConnectionStarted_GameConstants_UnitChances::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientConnectionStarted.GameConstants.UnitChances)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientConnectionStarted_GameConstants_UnitChances::CopyFrom(const CMsgClientConnectionStarted_GameConstants_UnitChances& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientConnectionStarted.GameConstants.UnitChances)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientConnectionStarted_GameConstants::Clear() {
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

void CMsgClientConnectionStarted_GameConstants::MergeFrom(const CMsgClientConnectionStarted_GameConstants& from) {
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

void CMsgClientConnectionStarted_GameConstants::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientConnectionStarted.GameConstants)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientConnectionStarted_GameConstants::CopyFrom(const CMsgClientConnectionStarted_GameConstants& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientConnectionStarted.GameConstants)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientConnectionStarted_GameManager::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientConnectionStarted.GameManager)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  definition_set_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientConnectionStarted_GameManager::MergeFrom(const CMsgClientConnectionStarted_GameManager& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientConnectionStarted.GameManager)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_definition_set()) {
    set_definition_set(from.definition_set());
  }
}

void CMsgClientConnectionStarted_GameManager::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientConnectionStarted.GameManager)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientConnectionStarted_GameManager::CopyFrom(const CMsgClientConnectionStarted_GameManager& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientConnectionStarted.GameManager)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientConnectionStarted::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientConnectionStarted)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(game_constants_ != NULL);
      game_constants_->Clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(game_manager_ != NULL);
      game_manager_->Clear();
    }
  }
  if (cached_has_bits & 252u) {
    ::memset(&in_developer_mode_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&game_mode_) -
        reinterpret_cast<char*>(&in_developer_mode_)) + sizeof(game_mode_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientConnectionStarted::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientConnectionStarted)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientConnectionStarted* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientConnectionStarted>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientConnectionStarted)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientConnectionStarted)
    MergeFrom(*source);
  }
}

void CMsgClientConnectionStarted::MergeFrom(const CMsgClientConnectionStarted& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientConnectionStarted)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_game_constants()->::CMsgClientConnectionStarted_GameConstants::MergeFrom(from.game_constants());
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_game_manager()->::CMsgClientConnectionStarted_GameManager::MergeFrom(from.game_manager());
    }
    if (cached_has_bits & 0x00000004u) {
      in_developer_mode_ = from.in_developer_mode_;
    }
    if (cached_has_bits & 0x00000008u) {
      in_offline_mode_ = from.in_offline_mode_;
    }
    if (cached_has_bits & 0x00000010u) {
      is_listen_server_game_ = from.is_listen_server_game_;
    }
    if (cached_has_bits & 0x00000020u) {
      is_single_human_game_ = from.is_single_human_game_;
    }
    if (cached_has_bits & 0x00000040u) {
      match_mode_ = from.match_mode_;
    }
    if (cached_has_bits & 0x00000080u) {
      game_mode_ = from.game_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientConnectionStarted::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientConnectionStarted)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientConnectionStarted::CopyFrom(const CMsgClientConnectionStarted& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientConnectionStarted)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
