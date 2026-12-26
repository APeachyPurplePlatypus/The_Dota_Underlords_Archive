// src: RTTI CMsgUnitSnapshot
// host.dll 0x076fc0: CMsgUnitSnapshot::ByteSizeLong() const
//
// The body is the protoc 3.5.1 output for this message
// (work/protos/gen/dac_gamemessages.pb.cc, dac_gamemessages.proto), copied
// verbatim. Compiled with the valve profile plus /Ob3, the shipped codegen.
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gamemessages.pb.h"
#include <algorithm>
#include <google/protobuf/stubs/common.h>
#include <google/protobuf/stubs/port.h>
#include <google/protobuf/stubs/once.h>
#include <google/protobuf/io/coded_stream.h>
#include <google/protobuf/wire_format_lite_inl.h>
#include <google/protobuf/descriptor.h>
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>
#include <google/protobuf/wire_format.h>

size_t CMsgUnitSnapshot::ByteSizeLong() const {
// @@protoc_insertion_point(message_byte_size_start:CMsgUnitSnapshot)
  size_t total_size = 0;

  if (_internal_metadata_.have_unknown_fields()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        _internal_metadata_.unknown_fields());
  }
  // repeated string particle_attachment_names = 7;
  total_size += 1 *
      ::google::protobuf::internal::FromIntSize(this->particle_attachment_names_size());
  for (int i = 0, n = this->particle_attachment_names_size(); i < n; i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::StringSize(
      this->particle_attachment_names(i));
  }

  // repeated .EUnitKeyword keywords = 15;
  {
    size_t data_size = 0;
    unsigned int count = static_cast<unsigned int>(this->keywords_size());for (unsigned int i = 0; i < count; i++) {
      data_size += ::google::protobuf::internal::WireFormatLite::EnumSize(
        this->keywords(static_cast<int>(i)));
    }
    total_size += (1UL * count) + data_size;
  }

  // repeated .CMsgUnitAbilityCooldown ability_cooldowns = 29;
  {
    unsigned int count = static_cast<unsigned int>(this->ability_cooldowns_size());
    total_size += 2UL * count;
    for (unsigned int i = 0; i < count; i++) {
      total_size +=
        ::google::protobuf::internal::WireFormatLite::MessageSize(
          this->ability_cooldowns(static_cast<int>(i)));
    }
  }

  // repeated uint32 abilities_enabled = 30;
  {
    size_t data_size = ::google::protobuf::internal::WireFormatLite::
      UInt32Size(this->abilities_enabled_);
    total_size += 2 *
                  ::google::protobuf::internal::FromIntSize(this->abilities_enabled_size());
    total_size += data_size;
  }

  // repeated uint32 buff_status = 31;
  {
    size_t data_size = ::google::protobuf::internal::WireFormatLite::
      UInt32Size(this->buff_status_);
    total_size += 2 *
                  ::google::protobuf::internal::FromIntSize(this->buff_status_size());
    total_size += data_size;
  }

  if (_has_bits_[0 / 32] & 255u) {
    // optional .CMsgUnitPositionAndFacing position = 4;
    if (has_position()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSize(
          *this->position_);
    }

    // optional .CMsgUnitPositionAndFacing starting_position = 16;
    if (has_starting_position()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSize(
          *this->starting_position_);
    }

    // optional int32 entindex = 1;
    if (has_entindex()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->entindex());
    }

    // optional int32 unit_id = 2;
    if (has_unit_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->unit_id());
    }

    // optional int32 team_number = 3;
    if (has_team_number()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->team_number());
    }

    // optional int32 health = 5;
    if (has_health()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->health());
    }

    // optional int32 mana = 6;
    if (has_mana()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->mana());
    }

    // optional int32 rank = 8;
    if (has_rank()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->rank());
    }

  }
  if (_has_bits_[8 / 32] & 65280u) {
    // optional .EUnitAIState ai_state = 9;
    if (has_ai_state()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->ai_state());
    }

    // optional float cooldown_ratio = 10;
    if (has_cooldown_ratio()) {
      total_size += 1 + 4;
    }

    // optional uint32 kill_count = 12;
    if (has_kill_count()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->kill_count());
    }

    // optional uint32 kill_streak = 13;
    if (has_kill_streak()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->kill_streak());
    }

    // optional int32 max_health = 14;
    if (has_max_health()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->max_health());
    }

    // optional int32 summon_owner_entindex = 18;
    if (has_summon_owner_entindex()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->summon_owner_entindex());
    }

    // optional uint32 duel_bonus_damage = 19;
    if (has_duel_bonus_damage()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->duel_bonus_damage());
    }

    // optional int32 armor = 20;
    if (has_armor()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->armor());
    }

  }
  if (_has_bits_[16 / 32] & 16711680u) {
    // optional uint32 underlord_power = 21;
    if (has_underlord_power()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->underlord_power());
    }

    // optional uint32 status_label = 22;
    if (has_status_label()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->status_label());
    }

    // optional uint32 status_effect_index = 23;
    if (has_status_effect_index()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->status_effect_index());
    }

    // optional float attacks_per_second = 24;
    if (has_attacks_per_second()) {
      total_size += 2 + 4;
    }

    // optional int32 damage_min = 25;
    if (has_damage_min()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->damage_min());
    }

    // optional int32 damage_max = 26;
    if (has_damage_max()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->damage_max());
    }

    // optional int32 damage_bonus = 27;
    if (has_damage_bonus()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->damage_bonus());
    }

    // optional bool is_summoned = 17;
    if (has_is_summoned()) {
      total_size += 2 + 1;
    }

  }
  if (_has_bits_[24 / 32] & 4278190080u) {
    // optional bool full_update = 28;
    if (has_full_update()) {
      total_size += 2 + 1;
    }

    // optional bool force_big_healthbar = 32;
    if (has_force_big_healthbar()) {
      total_size += 2 + 1;
    }

    // optional bool can_move_to_bench = 35;
    if (has_can_move_to_bench()) {
      total_size += 2 + 1;
    }

    // optional uint32 override_item_slot = 33;
    if (has_override_item_slot()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->override_item_slot());
    }

    // optional int32 range_bonus = 34;
    if (has_range_bonus()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->range_bonus());
    }

    // optional float float_kill_count = 38;
    if (has_float_kill_count()) {
      total_size += 2 + 4;
    }

    // optional float cooldown_multiplier = 39;
    if (has_cooldown_multiplier()) {
      total_size += 2 + 4;
    }

    // optional bool can_be_sold = 36;
    if (has_can_be_sold()) {
      total_size += 2 + 1;
    }

  }
  if (_has_bits_[32 / 32] & 7u) {
    // optional bool recommended_for_placement = 37;
    if (has_recommended_for_placement()) {
      total_size += 2 + 1;
    }

    // optional bool client_synthesized_for_setup = 1001;
    if (has_client_synthesized_for_setup()) {
      total_size += 2 + 1;
    }

    // optional bool client_is_on_bench = 1002;
    if (has_client_is_on_bench()) {
      total_size += 2 + 1;
    }

  }
  int cached_size = ::google::protobuf::internal::ToCachedSize(total_size);
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = cached_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
