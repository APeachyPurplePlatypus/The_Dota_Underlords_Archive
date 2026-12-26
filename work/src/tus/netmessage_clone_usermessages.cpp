// src: RTTI .?AVCProtobufBinding@?$CNetMessagePB@...@@ (client.dll, server.dll): the vtable that holds the function in slot 10 names the
//      message, its number and the three other template arguments.
// The generated definitions allow Clone to inline the message copy constructor.
// Recipe: game area, 14.29.30148 valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include "../../protos/gen/usermessages.pb.cc"

// client.dll:0x78c040, server.dll:0x79a170
template google::protobuf::Message*
CNetMessagePB<104, CUserMessageCurrentTimescale, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x78c570, server.dll:0x79a6a0
template google::protobuf::Message*
CNetMessagePB<105, CUserMessageDesiredTimescale, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x78e250, server.dll:0x79c4d0
template google::protobuf::Message*
CNetMessagePB<132, CUserMessageAmmoDenied, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x790120, server.dll:0x79e3a0
template google::protobuf::Message*
CNetMessagePB<120, CUserMessageShake, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x790a80, server.dll:0x79ed00
template google::protobuf::Message*
CNetMessagePB<106, CUserMessageFade, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x791390, server.dll:0x79f660
template google::protobuf::Message*
CNetMessagePB<101, CUserMessageAchievementEvent, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x7918c0, server.dll:0x79fb90
template google::protobuf::Message*
CNetMessagePB<116, CUserMessageRumble, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x792880, server.dll:0x7a0b50
template google::protobuf::Message*
CNetMessagePB<129, CUserMessageVoiceSubtitle, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x7932b0, server.dll:0x7a1580
template google::protobuf::Message*
CNetMessagePB<102, CUserMessageCloseCaption, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x793710, server.dll:0x7a19e0
template google::protobuf::Message*
CNetMessagePB<103, CUserMessageCloseCaptionDirect, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x7945e0, server.dll:0x7a29d0
template google::protobuf::Message*
CNetMessagePB<144, CUserMessageAudioParameter, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x795d90, server.dll:0x7a4180
template google::protobuf::Message*
CNetMessagePB<126, CUserMessageTrain, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x7962c0, server.dll:0x7a46b0
template google::protobuf::Message*
CNetMessagePB<135, CUserMessageCreditsMsg, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x798010, server.dll:0x7a64f0
template google::protobuf::Message*
CNetMessagePB<146, CUserMsg_HudError, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x798470, server.dll:0x7a6950
template google::protobuf::Message*
CNetMessagePB<150, CUserMessageHapticsManagerPulse, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);

// client.dll:0x7988d0, server.dll:0x7a6db0
template google::protobuf::Message*
CNetMessagePB<151, CUserMessageHapticsManagerEffect, 13, 1, 1>::CProtobufBinding::Clone(const google::protobuf::Message*);
