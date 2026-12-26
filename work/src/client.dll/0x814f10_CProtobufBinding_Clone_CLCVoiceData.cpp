// src: RTTI - binding slot 10 at client.dll 0x814f10 (vftable 0xe768b8).
// The generated definitions allow Clone to inline the message copy constructor.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/netmessages.pb.cc"

template google::protobuf::Message*
CNetMessagePB<22, CCLCMsg_VoiceData, 6, 0, 0>::CProtobufBinding::Clone(
    const google::protobuf::Message*);
