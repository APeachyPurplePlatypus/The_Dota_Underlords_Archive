// src: RTTI .?AVCProtobufBinding@?$CNetMessagePB@...@@ (client.dll, server.dll): the vtable that holds the function in slot 10 names the
//      message, its number and the three other template arguments.
// The generated definitions allow Clone to inline the message copy constructor.
// Recipe: game area, 14.29.30148 valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/gametoolevents.pb.cc"

// client.dll:0x2f0b30, server.dll:0x41cca0
template google::protobuf::Message*
CNetMessagePB<-1, ToolEvent_SFMRecordingStateChanged, 11, 1, 0>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x786f40, server.dll:0x7765a0
template google::protobuf::Message*
CNetMessagePB<-1, DestroyEntityToolEvent, 11, 1, 0>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x78a2e0, server.dll:0x77cad0
template google::protobuf::Message*
CNetMessagePB<-1, SpawnEntityToolEventResult, 11, 1, 0>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x78a810, server.dll:0x77d000
template google::protobuf::Message*
CNetMessagePB<-1, ToolEvent_GetEntityInfo, 11, 1, 0>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x78b0f0, server.dll:0x77d8e0
template google::protobuf::Message*
CNetMessagePB<-1, ToolEvent_GetEntityInputs, 11, 1, 0>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x78bb20, server.dll:0x77e350
template google::protobuf::Message*
CNetMessagePB<-1, ToolEvent_SFMToolActiveStateChanged, 11, 1, 0>::CProtobufBinding::Clone(const google::protobuf::Message*);
