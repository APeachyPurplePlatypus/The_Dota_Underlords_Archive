#pragma once
// src: tier2 interface table entry "NetworkClientService_001" -> client.dll:0x111bef0 (table client.dll:0xcb7c60).
// Only the slot the client's disconnect event uses is declared; the others are numbered placeholders.

// Only the slot client.dll:0x7cd137 calls is declared; the others are numbered placeholders.
class INetworkGameClient {
public:
    virtual void Unk_00() = 0; virtual void Unk_01() = 0;
    virtual void OnLoopActivate() = 0; // slot 2 (+0x10) guess: name; client.dll:0x73b1ea
    virtual void Unk_03() = 0;
    virtual void Unk_04() = 0;
    virtual int GetServerTick() = 0; // slot 5 (+0x28) guess: name
};

class IGameSpawnGroupMgr; // client_spawngroup_mgr.h

class INetworkClientService {
public:
    virtual void Unk_00() = 0; virtual void Unk_01() = 0; virtual void Unk_02() = 0; virtual void Unk_03() = 0;
    virtual void Unk_04() = 0; virtual void Unk_05() = 0; virtual void Unk_06() = 0; virtual void Unk_07() = 0;
    virtual void Unk_08() = 0; virtual void Unk_09() = 0; virtual void Unk_10() = 0; virtual void Unk_11() = 0;
    virtual void Unk_12() = 0; virtual void Unk_13() = 0; virtual void Unk_14() = 0; virtual void Unk_15() = 0;
    virtual void Unk_16() = 0; virtual void Unk_17() = 0; virtual void Unk_18() = 0; virtual void Unk_19() = 0;
    virtual void Unk_20() = 0; virtual void Unk_21() = 0; virtual void Unk_22() = 0;
    virtual INetworkGameClient* GetNetworkGameClient() = 0; // slot 23 (+0xb8) guess: name, from the public SDK's GetIGameClient; client.dll:0x7cd12b
    virtual void SetSpawnGroupMgr(IGameSpawnGroupMgr* pSpawnGroupMgr) = 0; // slot 24 (+0xc0) guess: name; client.dll:0x73ba0d
    virtual void Unk_25() = 0; virtual void Unk_26() = 0; virtual void Unk_27() = 0;
    virtual void Unk_28() = 0; virtual void Unk_29() = 0; virtual void Unk_30() = 0; virtual void Unk_31() = 0;
    virtual void Unk_32() = 0; virtual void Unk_33() = 0;
    virtual bool IsConnected() = 0; // slot 34 (+0x110) guess: name; the voice recorder sends nothing without it, client.dll:0x80754e, 0x8070a3
    virtual void Unk_35() = 0;
    virtual void Unk_36() = 0; virtual void Unk_37() = 0;
    virtual const char* GetDisconnectReasonString() = 0; // slot 38 (+0x130) guess: name; passed as the "reason" value of "OnEngineDisconnectReason" (client.dll:0x77789d)
};

extern INetworkClientService* g_pNetworkClientService; // src: client.dll:0x111bef0
