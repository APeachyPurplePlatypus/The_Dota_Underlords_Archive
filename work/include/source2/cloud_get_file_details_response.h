#pragma once

// src: RTTI - CCloud_GetFileDetails_Response, steammessages_cloud.steamworkssdk.proto.
#include "cloud_user_file.h"

class CCloud_GetFileDetails_Response : public pb::Message {
public:
    static const CCloud_GetFileDetails_Response& default_instance();
    bool MergePartialFromCodedStream(pb::io::CodedInputStream* input) final;
    void Clear() final;
    void CopyFrom(const pb::Message& from) final;
    void MergeFrom(const pb::Message& from) final;
    void MergeFrom(const CCloud_GetFileDetails_Response& from);

private:
    pb::internal::InternalMetadataWithArena _internal_metadata_;
    pb::internal::HasBits<1> _has_bits_;
    mutable int _cached_size_;
    CCloud_UserFile* details_;
    CCloud_UserFile* mutable_details();
};

inline CCloud_UserFile* CCloud_GetFileDetails_Response::mutable_details() {
    _has_bits_[0] |= 1u;
    if (!details_)
        details_ = new CCloud_UserFile();
    return details_;
}
