#include "source2/player_incoming_invite_mutual_friend_list.h"
#include <google/protobuf/reflection_ops.h>

// src: RTTI CPlayer_IncomingInviteMutualFriendList, protobuf Message::CopyFrom
void CPlayer_IncomingInviteMutualFriendList::CopyFrom(const google::protobuf::Message& from) {
    if (&from == this) {
        return;
    }

    mutual_friend_account_ids_.Clear();
    steamid_ = 0;
    _has_bits_.Clear();
    _internal_metadata_.Clear();

    const auto* source = dynamic_cast<const CPlayer_IncomingInviteMutualFriendList*>(&from);
    if (!source) {
        google::protobuf::internal::ReflectionOps::Merge(from, this);
        return;
    }

    _internal_metadata_.MergeFrom(source->_internal_metadata_);
    mutual_friend_account_ids_.MergeFrom(source->mutual_friend_account_ids_);
    if (source->_has_bits_[0] & 1u) {
        const auto steamid = source->steamid_;
        _has_bits_[0] |= 1u;
        steamid_ = steamid;
    }
}
