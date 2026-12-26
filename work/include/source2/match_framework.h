#pragma once
// src: tier2 interface table entry "MATCHFRAMEWORK_001" -> client.dll:0x111bcc8 (table client.dll:0xcb7990);
//      interface and method names: Alien Swarm SDK public/matchmaking/imatchframework.h
//      (IMatchFramework::GetEventsSubscription, IMatchEventsSubscription::BroadcastEvent).

class KeyValues;

class IMatchEventsSubscription {
public:
    virtual void Subscribe(void* pListener) = 0;             // slot 0
    virtual void Unsubscribe(void* pListener) = 0;           // slot 1
    virtual void BroadcastEvent(KeyValues* pEvent) = 0;      // slot 2 (+0x10): client.dll:0x7778eb
};

class IMatchFramework {
public:
    virtual void Unk_00() = 0; virtual void Unk_01() = 0; virtual void Unk_02() = 0; virtual void Unk_03() = 0;
    virtual void Unk_04() = 0; virtual void Unk_05() = 0; virtual void Unk_06() = 0; virtual void Unk_07() = 0;
    virtual void Unk_08() = 0; virtual void Unk_09() = 0; virtual void Unk_10() = 0; virtual void Unk_11() = 0;
    virtual void Unk_12() = 0;
    virtual IMatchEventsSubscription* GetEventsSubscription() = 0; // slot 13 (+0x68): client.dll:0x7778df
};

extern IMatchFramework* g_pMatchFramework; // src: client.dll:0x111bcc8
