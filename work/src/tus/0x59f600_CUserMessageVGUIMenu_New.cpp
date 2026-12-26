// src: RTTI - client.dll vftable 0xe116d0, slot 2.
// src: schema - usermessages.proto, CUserMessageVGUIMenu.
// Callback 0x591520 constructs the default menu at 0x11412a0 after initializing Keys.
#include "pb_tier0_new.h"
#include "../../protos/gen/usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageVGUIMenu() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageVGUIMenuImpl);
}
}

CUserMessageVGUIMenu::CUserMessageVGUIMenu()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageVGUIMenu();
    _cached_size_ = 0;
    name_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    show_ = false;
}

CUserMessageVGUIMenu* CUserMessageVGUIMenu::New(google::protobuf::Arena* arena) const {
    auto* menu = new CUserMessageVGUIMenu;
    if (arena)
        arena->Own(menu);
    return menu;
}
