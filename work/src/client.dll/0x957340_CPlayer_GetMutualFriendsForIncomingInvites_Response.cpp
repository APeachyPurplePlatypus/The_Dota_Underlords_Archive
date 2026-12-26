#include "source2/player_incoming_invite_mutual_friend_list.h"
#include <google/protobuf/reflection_ops.h>

// src: RTTI CPlayer_GetMutualFriendsForIncomingInvites_Response, protobuf Message::CopyFrom.
void CPlayer_GetMutualFriendsForIncomingInvites_Response::CopyFrom(const google::protobuf::Message& from) {
    if (&from == this) {
        return;
    }

    incoming_invite_mutual_friends_lists_.Clear();
    _has_bits_.Clear();
    _internal_metadata_.Clear();

    const auto* source = dynamic_cast<const CPlayer_GetMutualFriendsForIncomingInvites_Response*>(&from);
    if (!source) {
        google::protobuf::internal::ReflectionOps::Merge(from, this);
        return;
    }

    _internal_metadata_.MergeFrom(source->_internal_metadata_);
    incoming_invite_mutual_friends_lists_.MergeFrom(source->incoming_invite_mutual_friends_lists_);
}
