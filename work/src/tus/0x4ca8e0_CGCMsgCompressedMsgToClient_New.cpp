// src: RTTI - client.dll vftable 0xdf0000, slot 3.
// src: schema - gcsdk_gcmessages.proto, CGCMsgCompressedMsgToClient.
// Callback 0x4ce1b0 initializes the default instance at 0x113cb38.
#include "pb_tier0_new.h"
#include "gcsdk_gcmessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gcsdk_5fgcmessages_2eproto {
void InitDefaultsCGCMsgCompressedMsgToClient() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCGCMsgCompressedMsgToClientImpl);
}
}

CGCMsgCompressedMsgToClient::CGCMsgCompressedMsgToClient()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gcsdk_5fgcmessages_2eproto::InitDefaultsCGCMsgCompressedMsgToClient();
    _cached_size_ = 0;
    compressed_msg_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    msg_id_ = 0;
}

CGCMsgCompressedMsgToClient*
CGCMsgCompressedMsgToClient::New(google::protobuf::Arena* arena) const {
    auto* message = new CGCMsgCompressedMsgToClient;
    if (arena)
        arena->Own(message);
    return message;
}
