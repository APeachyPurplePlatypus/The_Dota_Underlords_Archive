// src: FUN_0x033a10
// host.dll 0x033a10 (317 B): RepeatedPtrFieldBase::MergeFromInnerLoop<RepeatedPtrField<CMsgMatchStats_UnderlordStats>::TypeHandler>
// protoc 3.5.1 template instance. Element bytes match several generated classes of the same shape
// (see work/notes/host.dll-0x033a10.md); CMsgMatchStats_UnderlordStats is one representative.
// Ctor, SharedCtor and typed MergeFrom are the protoc output (dac_gcmessages_client.pb.cc) inlined here; InitDefaults stays out of line.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gcmessages_client.pb.h"

inline CMsgMatchStats_UnderlordStats::CMsgMatchStats_UnderlordStats()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgMatchStats_UnderlordStats();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgMatchStats.UnderlordStats)
}

inline void CMsgMatchStats_UnderlordStats::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&underlord_id_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&total_place_) -
      reinterpret_cast<char*>(&underlord_id_)) + sizeof(total_place_));
}

inline void CMsgMatchStats_UnderlordStats::MergeFrom(const CMsgMatchStats_UnderlordStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgMatchStats.UnderlordStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      underlord_id_ = from.underlord_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      total_players_ = from.total_players_;
    }
    if (cached_has_bits & 0x00000004u) {
      total_place_ = from.total_place_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

// src: RTTI CMsgMatchStats_UnderlordStats
void DriveMerge(::google::protobuf::RepeatedPtrField<CMsgMatchStats_UnderlordStats>* to, const ::google::protobuf::RepeatedPtrField<CMsgMatchStats_UnderlordStats>& from) {
  to->MergeFrom(from);
}
