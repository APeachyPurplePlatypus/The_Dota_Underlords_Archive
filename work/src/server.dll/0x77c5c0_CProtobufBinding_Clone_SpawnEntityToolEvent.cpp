// src: RTTI - SpawnEntityToolEvent binding slot 10 at server.dll 0x77c5c0 and client.dll 0x789dd0.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/gametoolevents.pb.cc"

template google::protobuf::Message*
CNetMessagePB<-1, SpawnEntityToolEvent, 11, 1, 0>::CProtobufBinding::Clone(
    const google::protobuf::Message*);
