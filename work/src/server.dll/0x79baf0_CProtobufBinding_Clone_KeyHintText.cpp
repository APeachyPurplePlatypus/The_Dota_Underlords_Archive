// src: RTTI - CUserMessageKeyHintText binding at server.dll 0x79baf0 and client.dll 0x78d8c0.
// Include the generated definitions so the binding can inline the message copy constructor.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/usermessages.pb.cc"

template google::protobuf::Message*
CNetMessagePB<112, CUserMessageKeyHintText, 13, 1, 1>::CProtobufBinding::Clone(
    const google::protobuf::Message*);
