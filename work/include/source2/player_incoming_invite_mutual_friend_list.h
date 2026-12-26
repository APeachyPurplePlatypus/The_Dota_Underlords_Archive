#pragma once

#include <google/protobuf/generated_message_util.h>
#include <google/protobuf/message.h>
#include <google/protobuf/metadata.h>
#include <google/protobuf/repeated_field.h>

// src: RTTI CPlayer_IncomingInviteMutualFriendList, client slot 11.
// src: embedded client descriptor, optional fixed64 steamid (1), repeated uint32 mutual_friend_account_ids (2).
class CPlayer_IncomingInviteMutualFriendList : public google::protobuf::Message {
public:
    CPlayer_IncomingInviteMutualFriendList();
    CPlayer_IncomingInviteMutualFriendList* New() const override;
    CPlayer_IncomingInviteMutualFriendList* New(google::protobuf::Arena* arena) const override;
    bool IsInitialized() const override;
    int GetCachedSize() const override;
    google::protobuf::Metadata GetMetadata() const override;

    // src: schema - child reset inlined into response Clear at client.dll 0x9570e0.
    void Clear() override final {
        mutual_friend_account_ids_.Clear();
        steamid_ = 0;
        _has_bits_.Clear();
        _internal_metadata_.Clear();
    }

    void CopyFrom(const google::protobuf::Message& from) override;
    void MergeFrom(const google::protobuf::Message& from) override;
    bool MergePartialFromCodedStream(google::protobuf::io::CodedInputStream* input) override;
    void SerializeWithCachedSizes(google::protobuf::io::CodedOutputStream* output) const override;
    google::protobuf::uint8* InternalSerializeWithCachedSizesToArray(
        bool deterministic, google::protobuf::uint8* target) const override;
    size_t ByteSizeLong() const override;

private:
    google::protobuf::internal::InternalMetadataWithArena _internal_metadata_;
    google::protobuf::internal::HasBits<1> _has_bits_;
    mutable int _cached_size_;
    google::protobuf::RepeatedField<google::protobuf::uint32> mutual_friend_account_ids_;
    google::protobuf::uint64 steamid_;
};

// src: RTTI and embedded descriptor - repeated incoming_invite_mutual_friends_lists (1).
class CPlayer_GetMutualFriendsForIncomingInvites_Response : public google::protobuf::Message {
public:
    void Clear() override;
    void CopyFrom(const google::protobuf::Message& from) override;
    void MergeFrom(const google::protobuf::Message& from) override;

private:
    google::protobuf::internal::InternalMetadataWithArena _internal_metadata_;
    google::protobuf::internal::HasBits<1> _has_bits_;
    mutable int _cached_size_;
    google::protobuf::RepeatedPtrField<CPlayer_IncomingInviteMutualFriendList>
        incoming_invite_mutual_friends_lists_;
};
