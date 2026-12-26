// src: RTTI - client.dll vftable 0xdb2f20, slot 3.
// src: schema - dac_gamemessages.proto, CMsgClientAccountSyncStorageFile.
// The callback at 0x36ef80 initializes the same default instance (0x1133a30)
// that the constructor excludes from recursive initialization.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgClientAccountSyncStorageFile() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientAccountSyncStorageFileImpl);
}
}

CMsgClientAccountSyncStorageFile::CMsgClientAccountSyncStorageFile()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgClientAccountSyncStorageFile();
    _cached_size_ = 0;
    version_ = 0;
}

CMsgClientAccountSyncStorageFile*
CMsgClientAccountSyncStorageFile::New(google::protobuf::Arena* arena) const {
    auto* file = new CMsgClientAccountSyncStorageFile;
    if (arena)
        arena->Own(file);
    return file;
}
