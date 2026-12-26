// src: schema - protoc 3.5.1 Clear methods from dac_gcmessages_common.proto and dac_gamemessages.proto.
#include "dac_gamemessages.pb.h"

void CMsgGameModeSettings::clear_settings() {
  switch (settings_case()) {
    case kPuzzleId: {
      // No need to clear
      break;
    }
    case kTutorialPhase: {
      // No need to clear
      break;
    }
    case kSandboxShareCode: {
      settings_.sandbox_share_code_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
      break;
    }
    case kStreetfightSettings: {
      delete settings_.streetfight_settings_;
      break;
    }
    case SETTINGS_NOT_SET: {
      break;
    }
  }
  _oneof_case_[0] = SETTINGS_NOT_SET;
}

void CMsgGameModeSettings::Clear() {
  clear_settings();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientConnectionStarted_GameConstants_UnitChances::Clear() {
  chance_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientConnectionStarted_GameConstants::Clear() {
  player_experience_table_.Clear();
  unit_tier_chances_.Clear();
  loot_round_numbers_.Clear();
  const ::google::protobuf::uint32 cached_has_bits = _has_bits_[0];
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
