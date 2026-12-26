// src: RTTI - GCSDK::CProtoBufMsgMemoryPool<CMsgClientToGCPartyAction>, slot 2
#include "source2/gcsdk_mempool.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

// src: schema - dac_gcmessages_client.proto, protobuf 3.5.1.
// This allocation inlines the message constructor and its per-type once check.
namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgClientToGCPartyActionImpl();

void InitDefaultsCMsgClientToGCPartyAction() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToGCPartyActionImpl);
}
}

CMsgClientToGCPartyAction::CMsgClientToGCPartyAction() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance()) {
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCPartyAction();
    }
    _cached_size_ = 0;
    constexpr size_t nFields = offsetof(CMsgClientToGCPartyAction, uint_value_)
                             - offsetof(CMsgClientToGCPartyAction, party_id_) + sizeof(uint_value_);
    ::memset(&party_id_, 0, nFields);
    action_id_ = k_eKickUser;
}

namespace GCSDK {

template <typename T>
google::protobuf::Message* CProtoBufMsgMemoryPool<T>::InternalAlloc() {
    return new (g_pMemAlloc->Alloc(sizeof(T))) T;
}

template google::protobuf::Message* CProtoBufMsgMemoryPool<CMsgClientToGCPartyAction>::InternalAlloc();

} // namespace GCSDK
