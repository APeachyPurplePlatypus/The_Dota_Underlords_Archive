// src: RTTI - CMsgSource1LegacyGameEventList binding, slot 10 in server.dll and client.dll.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/gameevents.pb.cc"

template google::protobuf::Message*
CNetMessagePB<205, CMsgSource1LegacyGameEventList, 10, 1, 1>::CProtobufBinding::Clone(
    const google::protobuf::Message*);
