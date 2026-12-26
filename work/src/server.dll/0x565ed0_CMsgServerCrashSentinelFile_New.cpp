// src: RTTI - server.dll CMsgServerCrashSentinelFile vtable 0xe9b548, slot 3.
// src: schema - dac_gcmessages_server.proto, CMsgServerCrashSentinelFile.
#include "pb_tier0_new.h"
#include "dac_gcmessages_server.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fserver_2eproto {
// src: str - 0x567520 names dac_gcmessages_server.pb.cc, constructs the
// default at 0x12653a0 and assigns the nested GameInfo default at 0x1264f10.
void InitDefaultsCMsgServerCrashSentinelFile()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCMsgServerCrashSentinelFileImpl);
}
}

CMsgServerCrashSentinelFile::CMsgServerCrashSentinelFile() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fserver_2eproto::InitDefaultsCMsgServerCrashSentinelFile();

    _cached_size_ = 0;
    const auto* first = reinterpret_cast<const char*>(&game_info_);
    const auto* last = reinterpret_cast<const char*>(&instance_id_);
    memset(&game_info_, 0, last - first + sizeof(instance_id_));
}

CMsgServerCrashSentinelFile* CMsgServerCrashSentinelFile::New(google::protobuf::Arena* arena) const
{
    auto* sentinel = new CMsgServerCrashSentinelFile;
    if (arena)
        arena->Own(sentinel);
    return sentinel;
}
