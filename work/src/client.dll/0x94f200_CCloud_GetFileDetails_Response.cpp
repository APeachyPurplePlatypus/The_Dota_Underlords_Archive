// src: RTTI - CCloud_GetFileDetails_Response::Clear, CopyFrom and MergeFrom.
// src: str - steammessages_cloud.steamworkssdk.proto embedded in client.dll.
// Field order, presence masks and final methods follow protoc 3.5.1.
#include "../../include/source2/cloud_get_file_details_response.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

void CCloud_GetFileDetails_Response::Clear() {
    if (_has_bits_[0] & 1u)
        details_->Clear();
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

void CCloud_GetFileDetails_Response::MergeFrom(const pb::Message& from) {
    const auto* source = pb::internal::DynamicCastToGenerated<const CCloud_GetFileDetails_Response>(&from);
    if (!source)
        pb::internal::ReflectionOps::Merge(from, this);
    else
        MergeFrom(*source);
}

void CCloud_GetFileDetails_Response::CopyFrom(const pb::Message& from) {
    if (&from == this)
        return;
    Clear();
    MergeFrom(from);
}
