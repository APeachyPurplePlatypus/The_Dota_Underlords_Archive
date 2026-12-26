// src: schema - generated gcsdk_gcmessages.proto (protoc 3.5.1), generalized CopyFrom.
// Reserve and the 64-bit MergeFrom specialization live in a separate TU.
#include <cstring>
#include "gcsdk_gcmessages.pb.h"
#include <google/protobuf/reflection_ops.h>

namespace google {
namespace protobuf {
extern template void RepeatedField<uint32>::Reserve(int);
extern template void RepeatedField<uint64>::MergeFrom(const RepeatedField<uint64>&);
}  // namespace protobuf
}  // namespace google

void CMsgGCToGCMasterUnsubscribeFromCache::CopyFrom(const google::protobuf::Message& from)
{
    if (&from == this)
        return;

    account_ids_.Clear();
    steam_ids_.Clear();
    if (_has_bits_[0] & 3u) {
        // protoc clears the contiguous scalar fields as one range.
        std::memset(&soid_id_, 0, sizeof(soid_id_) + sizeof(soid_type_));
    }
    _has_bits_.Clear();
    _internal_metadata_.Clear();

    const auto* source = dynamic_cast<const CMsgGCToGCMasterUnsubscribeFromCache*>(&from);
    if (!source) {
        google::protobuf::internal::ReflectionOps::Merge(from, this);
        return;
    }

    _internal_metadata_.MergeFrom(source->_internal_metadata_);
    account_ids_.MergeFrom(source->account_ids_);
    steam_ids_.MergeFrom(source->steam_ids_);
    const auto bits = source->_has_bits_[0];
    if (bits & 3u) {
        if (bits & 1u)
            soid_id_ = source->soid_id_;
        if (bits & 2u)
            soid_type_ = source->soid_type_;
        _has_bits_[0] |= bits;
    }
}
