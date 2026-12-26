// src: RTTI CMsgClientWelcomeDAC, client.dll vtable 0xdd39b8 slot 3.
// src: dac_gcmessages_client.proto, protoc 3.5.1. Callback 0x3dee50
// constructs the default instance at 0x1136140 skipped by the once guard.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgClientWelcomeDAC() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientWelcomeDACImpl);
}
}

CMsgClientWelcomeDAC::CMsgClientWelcomeDAC() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientWelcomeDAC();

    _cached_size_ = 0;
    patch_notes_preview_password_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    const auto scalarBytes = reinterpret_cast<char*>(&latest_client_version_) -
                             reinterpret_cast<char*>(&currency_) + sizeof(latest_client_version_);
    std::memset(&currency_, 0, scalarBytes);
}

CMsgClientWelcomeDAC* CMsgClientWelcomeDAC::New(google::protobuf::Arena* arena) const {
    auto* result = new CMsgClientWelcomeDAC;
    if (arena)
        arena->Own(result);
    return result;
}
