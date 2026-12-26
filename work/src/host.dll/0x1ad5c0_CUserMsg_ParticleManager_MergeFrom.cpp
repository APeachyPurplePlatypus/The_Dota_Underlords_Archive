// src: RTTI CUserMsg_ParticleManager (host.dll:0x1ad5c0, 3x 4,257 B)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/usermessages.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline CUserMsg_ParticleManager_ChangeControlPointAttachment::CUserMsg_ParticleManager_ChangeControlPointAttachment()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_ChangeControlPointAttachment();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.ChangeControlPointAttachment)
}

inline void CUserMsg_ParticleManager_ChangeControlPointAttachment::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&attachment_old_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&entity_handle_) -
      reinterpret_cast<char*>(&attachment_old_)) + sizeof(entity_handle_));
}

inline void CUserMsg_ParticleManager_ChangeControlPointAttachment::MergeFrom(const CUserMsg_ParticleManager_ChangeControlPointAttachment& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.ChangeControlPointAttachment)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      attachment_old_ = from.attachment_old_;
    }
    if (cached_has_bits & 0x00000002u) {
      attachment_new_ = from.attachment_new_;
    }
    if (cached_has_bits & 0x00000004u) {
      entity_handle_ = from.entity_handle_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

inline CUserMsg_ParticleManager_CreateParticle::CUserMsg_ParticleManager_CreateParticle()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_CreateParticle();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.CreateParticle)
}

inline void CUserMsg_ParticleManager_CreateParticle::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&particle_name_index_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&team_behavior_) -
      reinterpret_cast<char*>(&particle_name_index_)) + sizeof(team_behavior_));
}

inline void CUserMsg_ParticleManager_CreateParticle::MergeFrom(const CUserMsg_ParticleManager_CreateParticle& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.CreateParticle)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 63u) {
    if (cached_has_bits & 0x00000001u) {
      particle_name_index_ = from.particle_name_index_;
    }
    if (cached_has_bits & 0x00000002u) {
      attach_type_ = from.attach_type_;
    }
    if (cached_has_bits & 0x00000004u) {
      entity_handle_ = from.entity_handle_;
    }
    if (cached_has_bits & 0x00000008u) {
      entity_handle_for_modifiers_ = from.entity_handle_for_modifiers_;
    }
    if (cached_has_bits & 0x00000010u) {
      apply_voice_ban_rules_ = from.apply_voice_ban_rules_;
    }
    if (cached_has_bits & 0x00000020u) {
      team_behavior_ = from.team_behavior_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

inline CUserMsg_ParticleManager_DestroyParticle::CUserMsg_ParticleManager_DestroyParticle()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_DestroyParticle();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.DestroyParticle)
}

inline void CUserMsg_ParticleManager_DestroyParticle::SharedCtor() {
  _cached_size_ = 0;
  destroy_immediately_ = false;
}

inline void CUserMsg_ParticleManager_DestroyParticle::MergeFrom(const CUserMsg_ParticleManager_DestroyParticle& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.DestroyParticle)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_destroy_immediately()) {
    set_destroy_immediately(from.destroy_immediately());
  }
}

inline CUserMsg_ParticleManager_DestroyParticleInvolving::CUserMsg_ParticleManager_DestroyParticleInvolving()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_DestroyParticleInvolving();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.DestroyParticleInvolving)
}

inline void CUserMsg_ParticleManager_DestroyParticleInvolving::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&destroy_immediately_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&entity_handle_) -
      reinterpret_cast<char*>(&destroy_immediately_)) + sizeof(entity_handle_));
}

inline void CUserMsg_ParticleManager_DestroyParticleInvolving::MergeFrom(const CUserMsg_ParticleManager_DestroyParticleInvolving& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.DestroyParticleInvolving)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      destroy_immediately_ = from.destroy_immediately_;
    }
    if (cached_has_bits & 0x00000002u) {
      entity_handle_ = from.entity_handle_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

inline CUserMsg_ParticleManager_ReleaseParticleIndex::CUserMsg_ParticleManager_ReleaseParticleIndex()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_ReleaseParticleIndex();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.ReleaseParticleIndex)
}

inline void CUserMsg_ParticleManager_ReleaseParticleIndex::SharedCtor() {
  _cached_size_ = 0;
}

inline void CUserMsg_ParticleManager_ReleaseParticleIndex::MergeFrom(const CUserMsg_ParticleManager_ReleaseParticleIndex& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.ReleaseParticleIndex)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

inline CUserMsg_ParticleManager_SetControlPointModel::CUserMsg_ParticleManager_SetControlPointModel()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_SetControlPointModel();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.SetControlPointModel)
}

inline void CUserMsg_ParticleManager_SetControlPointModel::SharedCtor() {
  _cached_size_ = 0;
  model_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  control_point_ = 0;
}

inline void CUserMsg_ParticleManager_SetControlPointModel::MergeFrom(const CUserMsg_ParticleManager_SetControlPointModel& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.SetControlPointModel)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_model_name();
      model_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.model_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      control_point_ = from.control_point_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

inline CUserMsg_ParticleManager_SetControlPointSnapshot::CUserMsg_ParticleManager_SetControlPointSnapshot()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_SetControlPointSnapshot();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.SetControlPointSnapshot)
}

inline void CUserMsg_ParticleManager_SetControlPointSnapshot::SharedCtor() {
  _cached_size_ = 0;
  snapshot_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  control_point_ = 0;
}

inline void CUserMsg_ParticleManager_SetControlPointSnapshot::MergeFrom(const CUserMsg_ParticleManager_SetControlPointSnapshot& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.SetControlPointSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_snapshot_name();
      snapshot_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.snapshot_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      control_point_ = from.control_point_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

inline CUserMsg_ParticleManager_SetParticleFoWProperties::CUserMsg_ParticleManager_SetParticleFoWProperties()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_SetParticleFoWProperties();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.SetParticleFoWProperties)
}

inline void CUserMsg_ParticleManager_SetParticleFoWProperties::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&fow_control_point_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&fow_radius_) -
      reinterpret_cast<char*>(&fow_control_point_)) + sizeof(fow_radius_));
}

inline void CUserMsg_ParticleManager_SetParticleFoWProperties::MergeFrom(const CUserMsg_ParticleManager_SetParticleFoWProperties& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.SetParticleFoWProperties)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      fow_control_point_ = from.fow_control_point_;
    }
    if (cached_has_bits & 0x00000002u) {
      fow_control_point2_ = from.fow_control_point2_;
    }
    if (cached_has_bits & 0x00000004u) {
      fow_radius_ = from.fow_radius_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

inline CUserMsg_ParticleManager_SetParticleShouldCheckFoW::CUserMsg_ParticleManager_SetParticleShouldCheckFoW()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_SetParticleShouldCheckFoW();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.SetParticleShouldCheckFoW)
}

inline void CUserMsg_ParticleManager_SetParticleShouldCheckFoW::SharedCtor() {
  _cached_size_ = 0;
  check_fow_ = false;
}

inline void CUserMsg_ParticleManager_SetParticleShouldCheckFoW::MergeFrom(const CUserMsg_ParticleManager_SetParticleShouldCheckFoW& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.SetParticleShouldCheckFoW)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_check_fow()) {
    set_check_fow(from.check_fow());
  }
}

inline CUserMsg_ParticleManager_SetParticleText::CUserMsg_ParticleManager_SetParticleText()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_SetParticleText();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.SetParticleText)
}

inline void CUserMsg_ParticleManager_SetParticleText::SharedCtor() {
  _cached_size_ = 0;
  text_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

inline void CUserMsg_ParticleManager_SetParticleText::MergeFrom(const CUserMsg_ParticleManager_SetParticleText& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.SetParticleText)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_text()) {
    set_has_text();
    text_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.text_);
  }
}

inline CUserMsg_ParticleManager_SetSceneObjectGenericFlag::CUserMsg_ParticleManager_SetSceneObjectGenericFlag()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_SetSceneObjectGenericFlag();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.SetSceneObjectGenericFlag)
}

inline void CUserMsg_ParticleManager_SetSceneObjectGenericFlag::SharedCtor() {
  _cached_size_ = 0;
  flag_value_ = false;
}

inline void CUserMsg_ParticleManager_SetSceneObjectGenericFlag::MergeFrom(const CUserMsg_ParticleManager_SetSceneObjectGenericFlag& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.SetSceneObjectGenericFlag)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_flag_value()) {
    set_flag_value(from.flag_value());
  }
}

inline CUserMsg_ParticleManager_SetTextureAttribute::CUserMsg_ParticleManager_SetTextureAttribute()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_SetTextureAttribute();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.SetTextureAttribute)
}

inline void CUserMsg_ParticleManager_SetTextureAttribute::SharedCtor() {
  _cached_size_ = 0;
  attribute_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  texture_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

inline void CUserMsg_ParticleManager_SetTextureAttribute::MergeFrom(const CUserMsg_ParticleManager_SetTextureAttribute& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.SetTextureAttribute)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_attribute_name();
      attribute_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.attribute_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_texture_name();
      texture_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.texture_name_);
    }
  }
}

inline CUserMsg_ParticleManager_UpdateEntityPosition::CUserMsg_ParticleManager_UpdateEntityPosition()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_UpdateEntityPosition();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.UpdateEntityPosition)
}

inline void CUserMsg_ParticleManager_UpdateEntityPosition::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&position_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&entity_handle_) -
      reinterpret_cast<char*>(&position_)) + sizeof(entity_handle_));
}

inline CUserMsg_ParticleManager_UpdateParticle::CUserMsg_ParticleManager_UpdateParticle()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_UpdateParticle();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.UpdateParticle)
}

inline void CUserMsg_ParticleManager_UpdateParticle::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&position_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&control_point_) -
      reinterpret_cast<char*>(&position_)) + sizeof(control_point_));
}

inline CUserMsg_ParticleManager_UpdateParticleEnt::CUserMsg_ParticleManager_UpdateParticleEnt()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_UpdateParticleEnt();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.UpdateParticleEnt)
}

inline void CUserMsg_ParticleManager_UpdateParticleEnt::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&fallback_position_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&include_wearables_) -
      reinterpret_cast<char*>(&fallback_position_)) + sizeof(include_wearables_));
}

inline CUserMsg_ParticleManager_UpdateParticleFallback::CUserMsg_ParticleManager_UpdateParticleFallback()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_UpdateParticleFallback();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.UpdateParticleFallback)
}

inline void CUserMsg_ParticleManager_UpdateParticleFallback::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&position_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&control_point_) -
      reinterpret_cast<char*>(&position_)) + sizeof(control_point_));
}

inline CUserMsg_ParticleManager_UpdateParticleFwd::CUserMsg_ParticleManager_UpdateParticleFwd()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_UpdateParticleFwd();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.UpdateParticleFwd)
}

inline void CUserMsg_ParticleManager_UpdateParticleFwd::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&forward_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&control_point_) -
      reinterpret_cast<char*>(&forward_)) + sizeof(control_point_));
}

inline CUserMsg_ParticleManager_UpdateParticleOffset::CUserMsg_ParticleManager_UpdateParticleOffset()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_UpdateParticleOffset();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.UpdateParticleOffset)
}

inline void CUserMsg_ParticleManager_UpdateParticleOffset::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_offset_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&control_point_) -
      reinterpret_cast<char*>(&origin_offset_)) + sizeof(control_point_));
}

inline CUserMsg_ParticleManager_UpdateParticleOrient::CUserMsg_ParticleManager_UpdateParticleOrient()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_UpdateParticleOrient();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.UpdateParticleOrient)
}

inline void CUserMsg_ParticleManager_UpdateParticleOrient::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&forward_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&control_point_) -
      reinterpret_cast<char*>(&forward_)) + sizeof(control_point_));
}

inline CUserMsg_ParticleManager_UpdateParticleSetFrozen::CUserMsg_ParticleManager_UpdateParticleSetFrozen()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_UpdateParticleSetFrozen();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.UpdateParticleSetFrozen)
}

inline void CUserMsg_ParticleManager_UpdateParticleSetFrozen::SharedCtor() {
  _cached_size_ = 0;
  set_frozen_ = false;
}

inline void CUserMsg_ParticleManager_UpdateParticleSetFrozen::MergeFrom(const CUserMsg_ParticleManager_UpdateParticleSetFrozen& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.UpdateParticleSetFrozen)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_set_frozen()) {
    set_set_frozen(from.set_frozen());
  }
}

inline CUserMsg_ParticleManager_UpdateParticleShouldDraw::CUserMsg_ParticleManager_UpdateParticleShouldDraw()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManager_UpdateParticleShouldDraw();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CUserMsg_ParticleManager.UpdateParticleShouldDraw)
}

inline void CUserMsg_ParticleManager_UpdateParticleShouldDraw::SharedCtor() {
  _cached_size_ = 0;
  should_draw_ = false;
}

inline void CUserMsg_ParticleManager_UpdateParticleShouldDraw::MergeFrom(const CUserMsg_ParticleManager_UpdateParticleShouldDraw& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager.UpdateParticleShouldDraw)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_should_draw()) {
    set_should_draw(from.should_draw());
  }
}

void CUserMsg_ParticleManager::MergeFrom(const CUserMsg_ParticleManager& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CUserMsg_ParticleManager)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_release_particle_index()->::CUserMsg_ParticleManager_ReleaseParticleIndex::MergeFrom(from.release_particle_index());
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_create_particle()->::CUserMsg_ParticleManager_CreateParticle::MergeFrom(from.create_particle());
    }
    if (cached_has_bits & 0x00000004u) {
      mutable_destroy_particle()->::CUserMsg_ParticleManager_DestroyParticle::MergeFrom(from.destroy_particle());
    }
    if (cached_has_bits & 0x00000008u) {
      mutable_destroy_particle_involving()->::CUserMsg_ParticleManager_DestroyParticleInvolving::MergeFrom(from.destroy_particle_involving());
    }
    if (cached_has_bits & 0x00000010u) {
      mutable_update_particle()->::CUserMsg_ParticleManager_UpdateParticle::MergeFrom(from.update_particle());
    }
    if (cached_has_bits & 0x00000020u) {
      mutable_update_particle_fwd()->::CUserMsg_ParticleManager_UpdateParticleFwd::MergeFrom(from.update_particle_fwd());
    }
    if (cached_has_bits & 0x00000040u) {
      mutable_update_particle_orient()->::CUserMsg_ParticleManager_UpdateParticleOrient::MergeFrom(from.update_particle_orient());
    }
    if (cached_has_bits & 0x00000080u) {
      mutable_update_particle_fallback()->::CUserMsg_ParticleManager_UpdateParticleFallback::MergeFrom(from.update_particle_fallback());
    }
  }
  if (cached_has_bits & 65280u) {
    if (cached_has_bits & 0x00000100u) {
      mutable_update_particle_offset()->::CUserMsg_ParticleManager_UpdateParticleOffset::MergeFrom(from.update_particle_offset());
    }
    if (cached_has_bits & 0x00000200u) {
      mutable_update_particle_ent()->::CUserMsg_ParticleManager_UpdateParticleEnt::MergeFrom(from.update_particle_ent());
    }
    if (cached_has_bits & 0x00000400u) {
      mutable_update_particle_should_draw()->::CUserMsg_ParticleManager_UpdateParticleShouldDraw::MergeFrom(from.update_particle_should_draw());
    }
    if (cached_has_bits & 0x00000800u) {
      mutable_update_particle_set_frozen()->::CUserMsg_ParticleManager_UpdateParticleSetFrozen::MergeFrom(from.update_particle_set_frozen());
    }
    if (cached_has_bits & 0x00001000u) {
      mutable_change_control_point_attachment()->::CUserMsg_ParticleManager_ChangeControlPointAttachment::MergeFrom(from.change_control_point_attachment());
    }
    if (cached_has_bits & 0x00002000u) {
      mutable_update_entity_position()->::CUserMsg_ParticleManager_UpdateEntityPosition::MergeFrom(from.update_entity_position());
    }
    if (cached_has_bits & 0x00004000u) {
      mutable_set_particle_fow_properties()->::CUserMsg_ParticleManager_SetParticleFoWProperties::MergeFrom(from.set_particle_fow_properties());
    }
    if (cached_has_bits & 0x00008000u) {
      mutable_set_particle_text()->::CUserMsg_ParticleManager_SetParticleText::MergeFrom(from.set_particle_text());
    }
  }
  if (cached_has_bits & 8323072u) {
    if (cached_has_bits & 0x00010000u) {
      mutable_set_particle_should_check_fow()->::CUserMsg_ParticleManager_SetParticleShouldCheckFoW::MergeFrom(from.set_particle_should_check_fow());
    }
    if (cached_has_bits & 0x00020000u) {
      mutable_set_control_point_model()->::CUserMsg_ParticleManager_SetControlPointModel::MergeFrom(from.set_control_point_model());
    }
    if (cached_has_bits & 0x00040000u) {
      mutable_set_control_point_snapshot()->::CUserMsg_ParticleManager_SetControlPointSnapshot::MergeFrom(from.set_control_point_snapshot());
    }
    if (cached_has_bits & 0x00080000u) {
      mutable_set_texture_attribute()->::CUserMsg_ParticleManager_SetTextureAttribute::MergeFrom(from.set_texture_attribute());
    }
    if (cached_has_bits & 0x00100000u) {
      mutable_set_scene_object_generic_flag()->::CUserMsg_ParticleManager_SetSceneObjectGenericFlag::MergeFrom(from.set_scene_object_generic_flag());
    }
    if (cached_has_bits & 0x00200000u) {
      type_ = from.type_;
    }
    if (cached_has_bits & 0x00400000u) {
      index_ = from.index_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}
