#pragma once

class CBasePlayer;
class CUserCmd;
class IMoveHelper;
class CMoveData;

// src: RTTI (.?AVCPlayerMove@@, vtable server.dll:0xe0a618, 7 slots; .?AVCDACPlayerMove@@, vtable server.dll:0xe0a5c0, 7 slots)
//      Source SDK 2013 game/server/player_move.h (slot 0 dtor 0x39f2a0, slot 1 RunCommand 0x8f6720 / CDACPlayerMove 0x39f300,
//      slot 2 SetupMove, slot 3 FinishMove 0x8f6550).
class CPlayerMove {
public:
    virtual ~CPlayerMove(); // slot 0 (+0x00): server.dll:0x39f2a0
    virtual void RunCommand(CBasePlayer* player, CUserCmd* ucmd, IMoveHelper* moveHelper); // slot 1 (+0x08): server.dll:0x8f6720
    virtual void SetupMove(CBasePlayer* player, CUserCmd* ucmd, IMoveHelper* pHelper, CMoveData* move); // slot 2 (+0x10)
    virtual void FinishMove(CBasePlayer* player, CUserCmd* ucmd, CMoveData* move); // slot 3 (+0x18): server.dll:0x8f6550
};

class CDACPlayerMove : public CPlayerMove {
public:
    void RunCommand(CBasePlayer* player, CUserCmd* ucmd, IMoveHelper* moveHelper) override; // slot 1 (+0x08): server.dll:0x39f300
};
