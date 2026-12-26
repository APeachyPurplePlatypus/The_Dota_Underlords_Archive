// game/server/dac/dac_player_move.cpp
// src: RTTI (.?AVCDACPlayerMove@@, vtable server.dll:0xe0a5c0 slot 1; base .?AVCPlayerMove@@, vtable 0xe0a618 slot 1 = 0x8f6720);
//      schema (work/schemas/server.dll.json: CBasePlayer::m_nTickBase +0x137c);
//      Source SDK 2013 game/server/player_move.cpp CPlayerMove::RunCommand (advances m_nTickBase by 1).
// Reconstructed Source 2 server CDACPlayerMove::RunCommand (server.dll:0x39f300, 72 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/dac_player_move.h"
#include "source2/server_entities.h"

// server.dll:0x39f300 (72 B, vtable slot 1)
void CDACPlayerMove::RunCommand(CBasePlayer* player, CUserCmd* ucmd, IMoveHelper* moveHelper) {
    (void)ucmd;
    (void)moveHelper;
    player->m_nTickBase = player->m_nTickBase + 1;
}
