// src: RTTI - client.dll CMsgClientServerHeader vftable 0xdb6c40, slot 3.
// src: schema - dac_gamemessages.proto, CMsgClientServerHeader.
// Callback 0x36d760 constructs the default instance at 0x1135340,
// the same address excluded by the constructor's recursion check.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgClientServerHeader() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientServerHeaderImpl);
}
}

CMsgClientServerHeader::CMsgClientServerHeader()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgClientServerHeader();
    _cached_size_ = 0;
    payload_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    msg_id_ = 2;
}

CMsgClientServerHeader* CMsgClientServerHeader::New(google::protobuf::Arena* arena) const {
    auto* header = new CMsgClientServerHeader;
    if (arena)
        arena->Own(header);
    return header;
}
