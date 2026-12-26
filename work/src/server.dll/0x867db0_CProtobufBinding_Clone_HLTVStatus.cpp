// src: RTTI - binding slot 10 at server.dll 0x867db0 and client.dll 0x869770.
// The generated definitions allow Clone to inline the message copy constructor.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/netmessages.pb.cc"

template google::protobuf::Message*
CNetMessagePB<62, CSVCMsg_HLTVStatus, 0, 1, 1>::CProtobufBinding::Clone(
    const google::protobuf::Message*);
