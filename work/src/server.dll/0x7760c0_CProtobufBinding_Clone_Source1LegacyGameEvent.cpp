// src: RTTI - CMsgSource1LegacyGameEvent binding, slot 10 in server.dll and client.dll.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/gameevents.pb.cc"

template google::protobuf::Message*
CNetMessagePB<207, CMsgSource1LegacyGameEvent, 5, 1, 1>::CProtobufBinding::Clone(
    const google::protobuf::Message*);
