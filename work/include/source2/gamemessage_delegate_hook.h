#pragma once
// src: RTTI CGameMessageDelegateHook<T>, CNetMessagePB<id, T, 13, 1, 1>, CUserMessagePB<id, T, 1>, CEntityMessagePB<id, T, 1> and
//      CFunctor2<void(*)(CUtlDelegate<void(const T&)>, T), CUtlDelegate<void(const T&)>, T, ...> of client.dll;
//      str "CGameMessageDelegateHook::Dispatch called for user message, but message was never hooked!".
#include <stdint.h>

#include "source2/tier1/callqueue.h"
#include "source2/tier1/utldelegate.h"
#include "source2/tier1_containers.h"

// guess: names of the parameters after the message type
template <int MsgId, typename PB_OBJECT_TYPE, int nGroup, bool bReliable, bool bUnk5>
class CNetMessagePB : public PB_OBJECT_TYPE {
public:
    ~CNetMessagePB() override {}
};

template <int MsgId, typename PB_OBJECT_TYPE, bool bReliable>
class CUserMessagePB : public CNetMessagePB<MsgId, PB_OBJECT_TYPE, 13, bReliable, true> {
public:
    bool IsForEntity(const CEntityHandle&) const { return true; } // guess: name. Only an entity message names a receiver
};

template <int MsgId, typename PB_OBJECT_TYPE, bool bReliable>
class CEntityMessagePB : public CUserMessagePB<MsgId, PB_OBJECT_TYPE, bReliable> {
public:
    // guess: name. A networked handle has 14 bits of index and 10 bits of serial number (client.dll:0x7e258c..0x7e25c3).
    CEntityHandle GetTargetEntity() const {
        CEntityHandle hEntity;
        if (this->has_entity_msg()) {
            uint32_t nNetworkedHandle = this->entity_msg().target_entity();
            if (nNetworkedHandle != 0xffffff)
                hEntity.m_Index = ((nNetworkedHandle & 0xffc000) << 1) | (nNetworkedHandle & 0x3fff);
        }
        return hEntity;
    }
    bool IsForEntity(const CEntityHandle& hEntity) const { return hEntity.m_Index == GetTargetEntity().m_Index; }
};

extern int32_t LOG_USER_MESSAGE;      // src: client.dll:0x115ac8c; guess: name
extern CCallQueue g_ClientCallQueue;  // src: client.dll:0x10b9e30; guess: name

// src: client.dll:0x7250f0 and its siblings; guess: name
template <typename T>
void DispatchQueuedGameMessage(CUtlDelegate<void(const T&)> handler, T msg);

template <typename T>
class CGameMessageDelegateHook {
public:
    virtual void UnregisterAndDelete(); // slot 0; names of the slots 0 and 1 as in IGameMessageDelegateHook (gamemessage_hooks.h)
    virtual void MarkShutdown();
    virtual void v02(); virtual void v03();
    virtual ~CGameMessageDelegateHook();
    virtual bool Dispatch(const T& msg); // slot 5

    uint8_t m_Opaque08[0x38];               // +0x08 // RULE-EXCEPTION: filler-member, listener part of the hook
    CUtlDelegate<void(const T&)> m_Handler; // +0x40
    CEntityHandle m_hEntity;                // +0x50 of an entity message
    bool m_bHooked;                         // +0x54
    bool m_bQueued;                         // +0x55
    bool m_bMarkedForDestruction;           // +0x56
};

template <typename T>
bool CGameMessageDelegateHook<T>::Dispatch(const T& msg) {
    if (!m_bHooked) {
        if (LoggingSystem_IsChannelEnabled(LOG_USER_MESSAGE, LS_ASSERT))
            LoggingSystem_Log(LOG_USER_MESSAGE, LS_ASSERT, "CGameMessageDelegateHook::Dispatch called for user message, but message was never hooked!\n");
        return true;
    }
    if (m_bMarkedForDestruction) {
        if (LoggingSystem_IsChannelEnabled(LOG_USER_MESSAGE, LS_ASSERT))
            LoggingSystem_Log(LOG_USER_MESSAGE, LS_ASSERT, "CGameMessageDelegateHook::Dispatch called for user message but messages are marked for destruction, ignoring!\n");
        return true;
    }
    if (msg.IsForEntity(m_hEntity)) {
        if (m_bQueued)
            g_ClientCallQueue.QueueCall(&DispatchQueuedGameMessage<T>, m_Handler, msg);
        else
            m_Handler(msg);
    }
    return true;
}
