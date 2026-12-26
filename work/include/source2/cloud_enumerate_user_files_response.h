#pragma once

// src: RTTI - CCloud_EnumerateUserFiles_Response::Clear.
// src: str - steammessages_cloud.steamworkssdk.proto embedded in client.dll.
// The response contains repeated CCloud_UserFile files and optional uint32 total_files.
#include "cloud_user_file.h"
#include <google/protobuf/repeated_field.h>

class CCloud_EnumerateUserFiles_Response : public pb::Message {
public:
    void Clear() final;
    bool MergePartialFromCodedStream(pb::io::CodedInputStream* input) final;

private:
    pb::internal::InternalMetadataWithArena _internal_metadata_;
    pb::internal::HasBits<1> _has_bits_;
    mutable int _cached_size_;
    pb::RepeatedPtrField<CCloud_UserFile> files_;
    pb::uint32 total_files_;
};
