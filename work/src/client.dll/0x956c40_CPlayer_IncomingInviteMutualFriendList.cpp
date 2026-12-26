#include "source2/player_incoming_invite_mutual_friend_list.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite.h>

// src: RTTI CPlayer_IncomingInviteMutualFriendList slot 11, client.dll 0x956c40
size_t CPlayer_IncomingInviteMutualFriendList::ByteSizeLong() const {
    using namespace google::protobuf::internal;
    size_t total_size = 0;
    if (_internal_metadata_.have_unknown_fields()) {
        total_size += WireFormat::ComputeUnknownFieldsSize(
            _internal_metadata_.unknown_fields());
    }

    const size_t data_size = WireFormatLite::UInt32Size(mutual_friend_account_ids_);
    total_size += static_cast<unsigned>(mutual_friend_account_ids_.size()) + data_size;
    if (_has_bits_[0] & 1u) {
        total_size += 1 + 8;
    }

    _cached_size_ = ToCachedSize(total_size);
    return total_size;
}
