// src: RTTI .?AVCProtobufBinding@?$CNetMessagePB@...VCP2P_Ping@@...@@ (client.dll): the vtable 0xe76a20 holds the function in slot 10.
// The generated definitions allow Clone to inline the message copy constructor.
// Recipe: game area, 14.29.30148 valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/c_peer2peer_netmessages.pb.cc"

// client.dll:0x814810
template google::protobuf::Message*
CNetMessagePB<258, CP2P_Ping, 0, 1, 0>::CProtobufBinding::Clone(const google::protobuf::Message*);
