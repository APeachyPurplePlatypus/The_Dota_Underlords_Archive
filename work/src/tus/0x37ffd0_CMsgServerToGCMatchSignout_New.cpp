// src: RTTI - server.dll vftable 0xe9f3e0, slot 3, CMsgServerToGCMatchSignout::New().
// src: schema - dac_gcmessages_server.proto. InitDefaults callback 0x568960
// constructs the default instance at 0x1265b80 checked by the constructor.
#include "pb_tier0_new.h"
#include "../../protos/gen/dac_gcmessages_server.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fserver_2eproto {
void InitDefaultsCMsgServerToGCMatchSignout() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgServerToGCMatchSignoutImpl);
}
}

CMsgServerToGCMatchSignout::CMsgServerToGCMatchSignout()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fserver_2eproto::InitDefaultsCMsgServerToGCMatchSignout();
    _cached_size_ = 0;
    std::memset(&match_signout_, 0,
        offsetof(CMsgServerToGCMatchSignout, signout_start_time_) + sizeof(signout_start_time_) -
        offsetof(CMsgServerToGCMatchSignout, match_signout_));
}

CMsgServerToGCMatchSignout*
CMsgServerToGCMatchSignout::New(google::protobuf::Arena* arena) const {
    auto* signout = new CMsgServerToGCMatchSignout;
    if (arena)
        arena->Own(signout);
    return signout;
}
