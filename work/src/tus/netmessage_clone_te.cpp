// src: RTTI .?AVCProtobufBinding@?$CNetMessagePB@...@@ (client.dll, server.dll): the vtable that holds the function in slot 10 names the
//      message, its number and the three other template arguments.
// The generated definitions allow Clone to inline the message copy constructor.
// Recipe: game area, 14.29.30148 valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/te.pb.cc"

// client.dll:0x8d4200, server.dll:0xa63b40
template google::protobuf::Message*
CNetMessagePB<413, CMsgTEFizz, 5, 0, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);
