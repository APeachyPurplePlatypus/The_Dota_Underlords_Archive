// src: RTTI - CUserMessageShowMenu, slot 2 of server 0xed7238 and client 0xe14a28.
// The once callbacks (0x6af410 and 0x5917b0) construct the defaults compared
// in the constructor (0x126d728 and 0x1141210 respectively).
// src: schema - usermessages.proto, protoc 3.5.1.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <cstring>
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageShowMenu() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageShowMenuImpl);
}
}

CUserMessageShowMenu::CUserMessageShowMenu()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageShowMenu();

    _cached_size_ = 0;
    menustring_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    std::memset(&validslots_, 0, sizeof(validslots_) + sizeof(displaytime_) + sizeof(needmore_));
}

CUserMessageShowMenu*
CUserMessageShowMenu::New(google::protobuf::Arena* arena) const {
    auto* message = new CUserMessageShowMenu;
    if (arena)
        arena->Own(message);
    return message;
}
