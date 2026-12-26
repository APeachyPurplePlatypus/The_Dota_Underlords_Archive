// src: RTTI GCSDK::CProtoBufMsgMemoryPool<CMsgGCToClientCurrencyPricePoints>, slot 2.
// src: econ_gcmessages.proto and its generated protobuf 3.5.1 constructor.
#include "source2/gcsdk_mempool.h"
#include "econ_gcmessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_econ_5fgcmessages_2eproto {
void InitDefaultsCMsgGCToClientCurrencyPricePointsImpl(); // client.dll 0x482370
}

CMsgGCToClientCurrencyPricePoints::CMsgGCToClientCurrencyPricePoints()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance()) {
        static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
        google::protobuf::GoogleOnceInit(
            &once, &protobuf_econ_5fgcmessages_2eproto::InitDefaultsCMsgGCToClientCurrencyPricePointsImpl);
    }
    _cached_size_ = 0;
}

static_assert(sizeof(CMsgGCToClientCurrencyPricePoints) == 0x48, "Message allocation size");

namespace GCSDK {
template <>
google::protobuf::Message* CProtoBufMsgMemoryPool<CMsgGCToClientCurrencyPricePoints>::InternalAlloc() {
    void* storage = g_pMemAlloc->Alloc(sizeof(CMsgGCToClientCurrencyPricePoints));
    return ::new (storage) CMsgGCToClientCurrencyPricePoints;
}
} // namespace GCSDK
