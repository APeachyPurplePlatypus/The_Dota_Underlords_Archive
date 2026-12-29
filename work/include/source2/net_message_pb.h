#pragma once
// src: RTTI .?AV?$CNetMessagePB@$0BAB@VCP2P_Voice@@$05$01$0A@@@ and its siblings: the network message around a generated protobuf class.
//      The class of the message object (CP2P_Voice_t, RTTI) derives from it.
#include "interfaces/inetworkmessages.h"

// guess: names of the parameters after the message type
template <int MsgId, typename PB_OBJECT_TYPE, int nGroup, int nReliability, int nUnknown>
class CNetMessagePB : public PB_OBJECT_TYPE {
public:
    class CProtobufBinding; // src: RTTI
    static CProtobufBinding s_Binding;            // src: client.dll:0x10924b0, 0x10924a8, 0x10924c0 for the messages 256 to 258
    static INetworkMessageInternal* s_pNetMessage; // guess: name; one pointer for each message, client.dll:0x118d9b0 for Shake

    ~CNetMessagePB() override {}

    // src: expanded at client.dll:0x7fca61, 0x7fd027, 0x7fd98f; guess: name
    static INetworkMessageInternal* GetNetMessage(INetworkMessages* pNetworkMessages) {
        if (!s_pNetMessage)
            s_pNetMessage = pNetworkMessages->FindOrCreateNetMessage(MsgId, reinterpret_cast<const IProtobufBinding*>(&s_Binding),
                                                                    sizeof(PB_OBJECT_TYPE), nullptr);
        return s_pNetMessage;
    }
};
