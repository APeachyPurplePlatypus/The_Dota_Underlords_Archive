#pragma once

// src: RTTI - CCloud_GetFileDetails_Response::Clear and CCloud_UserFile::Clear.
// src: str - steammessages_cloud.steamworkssdk.proto embedded in client.dll.
// Field order, presence masks and final methods follow protoc 3.5.1.
#include <google/protobuf/arenastring.h>
#include <google/protobuf/generated_message_util.h>
#include <google/protobuf/message.h>
#include <google/protobuf/metadata.h>
#include <google/protobuf/unknown_field_set.h>

namespace pb = google::protobuf;

class CCloud_UserFile : public pb::Message {
public:
    CCloud_UserFile();
    ~CCloud_UserFile() override;
    CCloud_UserFile* New() const final;
    pb::Metadata GetMetadata() const final;
    int GetCachedSize() const final;
    bool MergePartialFromCodedStream(pb::io::CodedInputStream* input) final;
    static const CCloud_UserFile& default_instance();
    void Clear() final;
    void SerializeWithCachedSizes(pb::io::CodedOutputStream* output) const final;
    pb::uint8* InternalSerializeWithCachedSizesToArray(bool deterministic, pb::uint8* target) const final;
    void CopyFrom(const pb::Message& from) final;
    void MergeFrom(const pb::Message& from) final;
    void MergeFrom(const CCloud_UserFile& from);

private:
    pb::internal::InternalMetadataWithArena _internal_metadata_;
    pb::internal::HasBits<1> _has_bits_;
    mutable int _cached_size_;
    pb::internal::ArenaStringPtr filename_;
    pb::internal::ArenaStringPtr url_;
    pb::uint64 ugcid_;
    pb::uint32 appid_;
    pb::uint32 file_size_;
    pb::uint64 timestamp_;
    pb::uint64 steamid_creator_;
};

inline void CCloud_UserFile::Clear() {
    const pb::uint32 bits = _has_bits_[0];
    if (bits & 3u) {
        if (bits & 1u)
            (*filename_.UnsafeRawStringPointer())->clear();
        if (bits & 2u)
            (*url_.UnsafeRawStringPointer())->clear();
    }
    if (bits & 0x7cu) {
        const auto span = reinterpret_cast<char*>(&steamid_creator_) -
                          reinterpret_cast<char*>(&ugcid_) + sizeof(steamid_creator_);
        memset(&ugcid_, 0, span);
    }
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

extern CCloud_UserFile _CCloud_UserFile_default_instance_;
void InitDefaultsCCloud_UserFile();

inline CCloud_UserFile::CCloud_UserFile() : _internal_metadata_(nullptr) {
    if (this != &_CCloud_UserFile_default_instance_)
        InitDefaultsCCloud_UserFile();
    _cached_size_ = 0;
    filename_.UnsafeSetDefault(&pb::internal::GetEmptyStringAlreadyInited());
    url_.UnsafeSetDefault(&pb::internal::GetEmptyStringAlreadyInited());
    memset(&ugcid_, 0, reinterpret_cast<char*>(&steamid_creator_) -
                       reinterpret_cast<char*>(&ugcid_) + sizeof(steamid_creator_));
}
