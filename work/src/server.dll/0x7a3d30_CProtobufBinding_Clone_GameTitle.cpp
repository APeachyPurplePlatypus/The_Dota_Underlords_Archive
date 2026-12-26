// src: RTTI - CUserMessageGameTitle binding at server.dll 0x7a3d30 and client.dll 0x795940.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/usermessages.pb.cc"

template google::protobuf::Message*
CNetMessagePB<107, CUserMessageGameTitle, 13, 1, 1>::CProtobufBinding::Clone(
    const google::protobuf::Message*);
