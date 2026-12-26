// src: RTTI GCSDK::CProtoBufMsgMemoryPool<CMsgGCToClientGameModifiersUpdated>, slot 2.
// src: dac_gcmessages_client.proto and its generated protobuf 3.5.1 constructor.
#include "source2/gcsdk_mempool.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgGCToClientGameModifiersUpdatedImpl(); // client.dll 0x3e3140
}

CMsgGCToClientGameModifiersUpdated::CMsgGCToClientGameModifiersUpdated()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance()) {
        static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
        google::protobuf::GoogleOnceInit(
            &once, &protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgGCToClientGameModifiersUpdatedImpl);
    }
    _cached_size_ = 0;
    std::memset(&game_modifiers_, 0, sizeof(game_modifiers_) + sizeof(next_update_time_));
}

static_assert(sizeof(CMsgGCToClientGameModifiersUpdated) == 0x28, "Message allocation size");

namespace GCSDK {
template <>
google::protobuf::Message* CProtoBufMsgMemoryPool<CMsgGCToClientGameModifiersUpdated>::InternalAlloc() {
    void* storage = g_pMemAlloc->Alloc(sizeof(CMsgGCToClientGameModifiersUpdated));
    return ::new (storage) CMsgGCToClientGameModifiersUpdated;
}
} // namespace GCSDK
