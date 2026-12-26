// src: disasm (server.dll:0x1b7cd0, 269 B; queued on g_pThreadPool at server.dll:0x1b9112/0x1b9181 under "dac_dump_combat_protobufs").
//      guess - function name DumpCombatProtobuf; writes serialized CMsgRoundCombat to "saves/combat.R%u.P%u.pb" and deletes pCombat.

#include <string>

#include "source2/filesystem.h"
#include "source2/tier1/fmtstr.h"
#include "dac_gamemessages.pb.h"

extern IFileSystem* g_pFullFileSystem; // src: server.dll:0x1254320

class CDACGameRules;

// src: guess - CDACGameRules::DumpCombatProtobuf (server.dll:0x1b7cd0)
void DumpCombatProtobuf(CDACGameRules* pRules, uint32_t unRoundNumber, CMsgRoundCombat* pCombat)
{
    (void)pRules;
    std::string strData = pCombat->DebugString();
    FileHandle_t hFile = g_pFullFileSystem->Open(
        CFmtStr("saves/combat.R%u.P%u.pb", unRoundNumber, pCombat->player_player_slot()),
        "wb",
        "DEFAULT_WRITE_PATH");
    g_pFullFileSystem->Write(strData.c_str(), static_cast<int>(strData.size()), hFile);
    g_pFullFileSystem->Close(hFile);
    delete pCombat;
}
