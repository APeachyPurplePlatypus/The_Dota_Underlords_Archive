// src: RTTI - client.dll vftable 0xdd3da0, slot 3.
// src: schema - dac_gcmessages_client.proto, CMsgClientToGCPerformAutoActions.
// The callback at 0x3e2380 initializes the same default instance (0x1136090)
// that the constructor excludes from recursive initialization.
#include "pb_tier0_new.h"
#include "../../protos/gen/dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgClientToGCPerformAutoActions() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToGCPerformAutoActionsImpl);
}
}

CMsgClientToGCPerformAutoActions::CMsgClientToGCPerformAutoActions()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCPerformAutoActions();
    _cached_size_ = 0;
    memset(&event_id_, 0, sizeof(event_id_) + sizeof(client_version_));
}

CMsgClientToGCPerformAutoActions*
CMsgClientToGCPerformAutoActions::New(google::protobuf::Arena* arena) const {
    auto* message = new CMsgClientToGCPerformAutoActions;
    if (arena)
        arena->Own(message);
    return message;
}
