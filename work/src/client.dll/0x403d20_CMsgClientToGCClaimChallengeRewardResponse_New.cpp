// src: RTTI - client.dll vftable 0xdc4f30, slot 2 (New with arena).
// src: schema - dac_gcmessages_client.proto, result and rewards.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgClientToGCClaimChallengeRewardResponse()
{
    // Callback 0x3e1940 constructs the default response at 0x11367e8.
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(
        &once, InitDefaultsCMsgClientToGCClaimChallengeRewardResponseImpl);
}
}

CMsgClientToGCClaimChallengeRewardResponse::CMsgClientToGCClaimChallengeRewardResponse()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCClaimChallengeRewardResponse();
    _cached_size_ = 0;
    std::memset(&rewards_, 0, sizeof(rewards_) + sizeof(result_));
}

CMsgClientToGCClaimChallengeRewardResponse*
CMsgClientToGCClaimChallengeRewardResponse::New(google::protobuf::Arena* arena) const
{
    auto* response = new CMsgClientToGCClaimChallengeRewardResponse;
    if (arena)
        arena->Own(response);
    return response;
}
