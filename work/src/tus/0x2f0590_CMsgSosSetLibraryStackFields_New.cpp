// src: RTTI - client.dll CMsgSosSetLibraryStackFields vftable 0xdeee68, slot 3.
// src: schema - gameevents.proto. The gameevents.pb.cc callback at 0x4be660
// constructs the default instance at 0x113bf78 via the constructor at 0x4c6840.
#include "pb_tier0_new.h"
#include "../../protos/gen/gameevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gameevents_2eproto {
void InitDefaultsCMsgSosSetLibraryStackFields() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSosSetLibraryStackFieldsImpl);
}
}

CMsgSosSetLibraryStackFields::CMsgSosSetLibraryStackFields()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gameevents_2eproto::InitDefaultsCMsgSosSetLibraryStackFields();
    _cached_size_ = 0;
    packed_fields_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    stack_hash_ = 0;
}

CMsgSosSetLibraryStackFields*
CMsgSosSetLibraryStackFields::New(google::protobuf::Arena* arena) const {
    auto* message = new CMsgSosSetLibraryStackFields;
    if (arena)
        arena->Own(message);
    return message;
}
