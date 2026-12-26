#include "source2/player_incoming_invite_mutual_friend_list.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite_inl.h>

// PROVISIONAL: pasted-def lint flags the sole out-of-line target at client.dll 0x956b90.
// src: RTTI CPlayer_IncomingInviteMutualFriendList, protobuf array serializer.
google::protobuf::uint8* CPlayer_IncomingInviteMutualFriendList::InternalSerializeWithCachedSizesToArray(
    bool /*deterministic*/, google::protobuf::uint8* target) const {
    using namespace google::protobuf::internal;
    if (_has_bits_[0] & 1u) {
        target = WireFormatLite::WriteFixed64ToArray(1, steamid_, target);
    }

    target = WireFormatLite::WriteUInt32ToArray(2, mutual_friend_account_ids_, target);

    if (_internal_metadata_.have_unknown_fields()) {
        target = WireFormat::SerializeUnknownFieldsToArray(_internal_metadata_.unknown_fields(), target);
    }
    return target;
}
