#pragma once

#include "source2/interfaces/inetworkmessages.h"

namespace google { namespace protobuf { class Message; } }

// src: guess - ToolGameSimulationDispatcher_001, slot 14 posts the result.
class IToolGameSimulationDispatcher {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual void RegisterEvent(INetworkMessageInternal* pEvent); // slot 11 (+0x58): server.dll:0x76e190, client.dll:0x778e10; guess: name
    virtual void v12(); virtual void v13();
    virtual void PostEvent(INetworkMessageInternal*, const google::protobuf::Message*);
};

extern IToolGameSimulationDispatcher* g_pToolEventSystem; // server 0x1254290, client 0x111bb90
