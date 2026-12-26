// src: RTTI - CUserMessageColoredText binding at server.dll 0x79d970 and client.dll 0x78f6f0.
// Include the generated definitions so the binding can inline the message copy constructor.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/usermessages.pb.cc"

template google::protobuf::Message*
CNetMessagePB<113, CUserMessageColoredText, 13, 1, 1>::CProtobufBinding::Clone(
    const google::protobuf::Message*);
