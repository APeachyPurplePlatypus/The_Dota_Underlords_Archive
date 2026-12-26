#include "source2/player_incoming_invite_mutual_friend_list.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite_inl.h>

// PROVISIONAL: pasted-def lint flags the sole out-of-line target at client.dll 0x956860.
// src: RTTI CPlayer_IncomingInviteMutualFriendList, MessageLite parse override.
// src: embedded descriptor for steamid (1) and mutual_friend_account_ids (2).
bool CPlayer_IncomingInviteMutualFriendList::MergePartialFromCodedStream(
    google::protobuf::io::CodedInputStream* input) {
    using namespace google::protobuf;
    using namespace google::protobuf::internal;

    for (;;) {
        const auto result = input->ReadTagWithCutoffNoLastTag(127u);
        const uint32 tag = result.first;
        if (!result.second)
            goto unusual;
        switch (WireFormatLite::GetTagFieldNumber(tag)) {
        case 1:
            if (static_cast<uint8>(tag) != 9)
                goto unusual;
            _has_bits_[0] |= 1u;
            if (!input->ReadLittleEndian64(&steamid_))
                return false;
            break;
        case 2:
            if (static_cast<uint8>(tag) == 16) {
                if (!WireFormatLite::ReadRepeatedPrimitive<uint32, WireFormatLite::TYPE_UINT32>(
                        1, 16u, input, &mutual_friend_account_ids_))
                    return false;
            } else if (static_cast<uint8>(tag) == 18) {
                if (!WireFormatLite::ReadPackedPrimitive<uint32, WireFormatLite::TYPE_UINT32>(
                        input, &mutual_friend_account_ids_))
                    return false;
            } else {
                goto unusual;
            }
            break;
        default:
        unusual:
            if (tag == 0)
                return true;
            if (!WireFormat::SkipField(input, tag, _internal_metadata_.mutable_unknown_fields()))
                return false;
        }
    }
}
