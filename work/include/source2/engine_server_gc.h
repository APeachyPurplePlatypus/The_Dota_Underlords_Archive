#pragma once
// src: vtable calls on the engine interface at server.dll:0x12b5fb8 (0x31c0f0, 0x31c190, 0x31c2c0, 0x9dc8f0); names marked public SDK
//      come from eiface.h. Moved out of server_gcsystem.h so that a source can use it without the entity headers.
#include <stdint.h>

#include "steamclientpublic.h"

class CGamestatsData;

class IEngineServerGC {
public:
    virtual void EngGcSlot0(); virtual void EngGcSlot1(); virtual void EngGcSlot2(); virtual void EngGcSlot3();
    virtual void EngGcSlot4(); virtual void EngGcSlot5(); virtual void EngGcSlot6(); virtual void EngGcSlot7();
    virtual void EngGcSlot8(); virtual void EngGcSlot9(); virtual void EngGcSlot10(); virtual void EngGcSlot11();
    virtual void EngGcSlot12(); virtual void EngGcSlot13(); virtual void EngGcSlot14();
    virtual int GetAppIDInt(); // slot 15 (+0x78), public SDK IVEngineServer::GetAppID; server.dll:0x8612f9, 0x8617c4
    virtual void EngGcSlot16();
    virtual EUniverse GetSteamUniverse(); // slot 17 (+0x88); src: server.dll:0x1ada51, 0x1c8cd3, 0x31b21e (compares with k_EUniversePublic)
    virtual void EngGcSlot18(); virtual void EngGcSlot19();
    virtual void EngGcSlot20(); virtual void EngGcSlot21(); virtual void EngGcSlot22(); virtual void EngGcSlot23();
    virtual void EngGcSlot24(); virtual void EngGcSlot25(); virtual void EngGcSlot26(); virtual void EngGcSlot27();
    virtual void EngGcSlot28(); virtual void EngGcSlot29(); virtual void EngGcSlot30(); virtual void EngGcSlot31();
    virtual void EngGcSlot32(); virtual void EngGcSlot33(); virtual void EngGcSlot34();
    virtual void ServerCommand(const char* pszCmd); // slot 35 (+0x118)
    virtual void EngGcSlot36(); virtual void EngGcSlot37(); virtual void EngGcSlot38(); virtual void EngGcSlot39();
    virtual void EngGcSlot40(); virtual void EngGcSlot41(); virtual void EngGcSlot42(); virtual void EngGcSlot43();
    virtual void EngGcSlot44(); virtual void EngGcSlot45(); virtual void EngGcSlot46(); virtual void EngGcSlot47();
    virtual void EngGcSlot48(); virtual void EngGcSlot49(); virtual void EngGcSlot50(); virtual void EngGcSlot51();
    virtual void EngGcSlot52(); virtual void EngGcSlot53(); virtual void EngGcSlot54(); virtual void EngGcSlot55();
    virtual void EngGcSlot56(); virtual void EngGcSlot57(); virtual void EngGcSlot58(); virtual void EngGcSlot59();
    virtual void EngGcSlot60(); virtual void EngGcSlot61(); virtual void EngGcSlot62(); virtual void EngGcSlot63();
    virtual void EngGcSlot64(); virtual void EngGcSlot65(); virtual void EngGcSlot66();
    virtual uint32_t GetAppID(); // slot 67 (+0x218), public SDK name; server.dll:0x31c1a3 compares it with app ids
    virtual void EngGcSlot68(); virtual void EngGcSlot69(); virtual void EngGcSlot70(); virtual void EngGcSlot71();
    virtual void EngGcSlot72();
    virtual CGamestatsData* GetGamestatsData(); // slot 73 (+0x248), public SDK IVEngineServer::GetGamestatsData; server.dll:0x8612a5, 0x861781
    virtual void EngGcSlot74(); virtual void EngGcSlot75();
    virtual void EngGcSlot76(); virtual void EngGcSlot77(); virtual void EngGcSlot78(); virtual void EngGcSlot79();
    virtual void EngGcSlot80(); virtual void EngGcSlot81(); virtual void EngGcSlot82(); virtual void EngGcSlot83();
    virtual void EngGcSlot84(); virtual void EngGcSlot85(); virtual void EngGcSlot86();
    virtual CSteamID GetGameServerSteamID(); // slot 87 (+0x2b8), public SDK name; server.dll:0x31c2d8
    virtual uint32_t GetGCAppID();           // slot 88 (+0x2c0), guess: name; the app id for the game coordinator (server.dll:0x9dc931)
};

extern IEngineServerGC* g_pEngineServerGC; // src: server.dll:0x12b5fb8
