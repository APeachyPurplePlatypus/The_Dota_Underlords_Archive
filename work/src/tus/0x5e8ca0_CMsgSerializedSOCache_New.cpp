// src: RTTI - server.dll vftable 0xeb4eb0, slot 3.
// src: schema - gcsdk_gcmessages.proto, CMsgSerializedSOCache.
// The once callback at 0x5ec540 constructs the default instance at 0x1269170.
#include "pb_tier0_new.h"
#include "gcsdk_gcmessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gcsdk_5fgcmessages_2eproto {
void InitDefaultsCMsgSerializedSOCache() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSerializedSOCacheImpl);
}
}

CMsgSerializedSOCache::CMsgSerializedSOCache()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gcsdk_5fgcmessages_2eproto::InitDefaultsCMsgSerializedSOCache();
    _cached_size_ = 0;
    ::memset(&file_version_, 0, sizeof(file_version_) + sizeof(gc_socache_file_version_));
}

CMsgSerializedSOCache* CMsgSerializedSOCache::New(google::protobuf::Arena* arena) const {
    auto* cache = new CMsgSerializedSOCache;
    if (arena)
        arena->Own(cache);
    return cache;
}
