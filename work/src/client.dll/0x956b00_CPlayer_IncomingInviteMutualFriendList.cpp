#include "source2/player_incoming_invite_mutual_friend_list.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite.h>

// src: RTTI CPlayer_IncomingInviteMutualFriendList, client.dll 0x956b00.
// Field numbers and wire types follow the embedded protobuf descriptor.
void CPlayer_IncomingInviteMutualFriendList::SerializeWithCachedSizes(
    google::protobuf::io::CodedOutputStream* output) const {
    using namespace google::protobuf::internal;
    if (_has_bits_[0] & 1u) {
        WireFormatLite::WriteFixed64(1, steamid_, output);
    }

    const int count = mutual_friend_account_ids_.size();
    for (int i = 0; i < count; ++i) {
        WireFormatLite::WriteUInt32(2, mutual_friend_account_ids_.Get(i), output);
    }

    if (_internal_metadata_.have_unknown_fields()) {
        WireFormat::SerializeUnknownFields(_internal_metadata_.unknown_fields(), output);
    }
}
