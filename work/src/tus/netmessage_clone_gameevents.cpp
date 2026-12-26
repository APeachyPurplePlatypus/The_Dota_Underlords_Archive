// src: RTTI .?AVCProtobufBinding@?$CNetMessagePB@...@@ (client.dll, server.dll): the vtable that holds the function in slot 10 names the
//      message, its number and the three other template arguments.
// The generated definitions allow Clone to inline the message copy constructor.
// Recipe: game area, 14.29.30148 valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/gameevents.pb.cc"

// client.dll:0x2ef320, server.dll:0x41b770
template google::protobuf::Message*
CNetMessagePB<209, CMsgSosStopSoundEvent, 4, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x2ef8f0, server.dll:0x41bc90
template google::protobuf::Message*
CNetMessagePB<212, CMsgSosStopSoundEventHash, 4, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x853b80
template google::protobuf::Message*
CNetMessagePB<202, CMsgClearWorldDecalsEvent, 12, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x853fe0
template google::protobuf::Message*
CNetMessagePB<203, CMsgClearEntityDecalsEvent, 12, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x854440
template google::protobuf::Message*
CNetMessagePB<204, CMsgClearDecalsForSkeletonInstanceEvent, 12, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);
