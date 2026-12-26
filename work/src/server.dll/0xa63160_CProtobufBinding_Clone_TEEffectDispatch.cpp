// src: RTTI - CMsgTEEffectDispatch binding at server.dll 0xa63160 and client.dll 0x8d3400.
// Include the generated definitions so the binding can inline the message copy constructor.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/te.pb.cc"

template google::protobuf::Message*
CNetMessagePB<400, CMsgTEEffectDispatch, 5, 0, 1>::CProtobufBinding::Clone(
    const google::protobuf::Message*);
