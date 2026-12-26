// src: RTTI CSODACParty_TeamInfo, client.dll vtable 0xdd7ac0 slot 3.
// src: dac_gcmessages_common.proto, protoc 3.5.1. The once callback at 0x42fab0
// constructs the default instance at 0x1138780 excluded by the constructor.
#include "pb_tier0_new.h"
#include "dac_gcmessages_common.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_dac_5fgcmessages_5fcommon_2eproto {
void InitDefaultsCSODACParty_TeamInfo() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCSODACParty_TeamInfoImpl);
}
}

CSODACParty_TeamInfo::CSODACParty_TeamInfo() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fcommon_2eproto::InitDefaultsCSODACParty_TeamInfo();

    _cached_size_ = 0;
    team_name_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    const auto scalarBytes = reinterpret_cast<char*>(&games_to_unlock_rename_) -
                             reinterpret_cast<char*>(&first_played_) + sizeof(games_to_unlock_rename_);
    std::memset(&first_played_, 0, scalarBytes);
}

CSODACParty_TeamInfo* CSODACParty_TeamInfo::New(google::protobuf::Arena* arena) const {
    auto* result = new CSODACParty_TeamInfo;
    if (arena)
        arena->Own(result);
    return result;
}
