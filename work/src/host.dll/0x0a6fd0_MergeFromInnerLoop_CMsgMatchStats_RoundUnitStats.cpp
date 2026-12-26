// src: FUN_0x0a6fd0
// host.dll 0x0a6fd0 (322 B): RepeatedPtrFieldBase::MergeFromInnerLoop<RepeatedPtrField<CMsgMatchStats_RoundUnitStats>::TypeHandler>
// protoc 3.5.1 template instance. Element bytes match several generated classes of the same shape
// (see work/notes/host.dll-0x0a6fd0.md); CMsgMatchStats_RoundUnitStats is one representative.
// Ctor, SharedCtor and typed MergeFrom are the protoc output (dac_gcmessages_client.pb.cc) inlined here; InitDefaults stays out of line.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gcmessages_client.pb.h"

inline CMsgMatchStats_RoundUnitStats::CMsgMatchStats_RoundUnitStats()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgMatchStats_RoundUnitStats();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgMatchStats.RoundUnitStats)
}

inline void CMsgMatchStats_RoundUnitStats::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&entity_id_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&num_losses_) -
      reinterpret_cast<char*>(&entity_id_)) + sizeof(num_losses_));
}

inline void CMsgMatchStats_RoundUnitStats::MergeFrom(const CMsgMatchStats_RoundUnitStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgMatchStats.RoundUnitStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      entity_id_ = from.entity_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      num_wins_ = from.num_wins_;
    }
    if (cached_has_bits & 0x00000004u) {
      final_place_ = from.final_place_;
    }
    if (cached_has_bits & 0x00000008u) {
      num_losses_ = from.num_losses_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

// src: RTTI CMsgMatchStats_RoundUnitStats
void DriveMerge(::google::protobuf::RepeatedPtrField<CMsgMatchStats_RoundUnitStats>* to, const ::google::protobuf::RepeatedPtrField<CMsgMatchStats_RoundUnitStats>& from) {
  to->MergeFrom(from);
}
