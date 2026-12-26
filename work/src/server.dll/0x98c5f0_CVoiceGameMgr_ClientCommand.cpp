// src: str "CVoiceGameMgr::ClientCommand: ..."; public Source SDK 2013 game/shared/voice_gamemgr.cpp CVoiceGameMgr::ClientCommand
#include "source2/server_entities.h"
#include "source2/server_voice_gamemgr.h"
#include "source2/client_command_args.h"
#include "source2/tier1/bitvec.h"

extern "C" int sscanf(const char* pszBuffer, const char* pszFormat, ...);
extern "C" int atoi(const char* pszText);
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

void VoiceServerDebug(const char* pFmt, ...); // server.dll:0x98c550

// guess: the player limit; the arrays below are 0x110 bytes apart, eight bytes for each player
#define VOICE_MAX_PLAYERS 34
typedef CBitVec<VOICE_MAX_PLAYERS> CPlayerBitVec;

extern CPlayerBitVec g_PlayerModEnable;                    // src: server.dll:0x1288478
extern CPlayerBitVec g_bWantModEnable;                     // src: server.dll:0x1288508
extern CPlayerBitVec g_BanMasks[VOICE_MAX_PLAYERS];        // src: server.dll:0x128d8e0
extern CPlayerBitVec g_SecondBanMasks[VOICE_MAX_PLAYERS];  // src: server.dll:0x128d9f0 guess: name; the second number of "vban"

// src: public Source SDK 2013 game/server/util.h ENTINDEX(CBaseEntity*)
static inline int ENTINDEX(const CBaseEntity* pEnt)
{
    CEntityIndex nIndex = pEnt->GetEntityIndex();
    return nIndex.Get();
}

// server.dll:0x98c5f0 (479 B)
bool CVoiceGameMgr::ClientCommand(CBasePlayer* pPlayer, const CCommand& args)
{
    int playerClientIndex = ENTINDEX(pPlayer) - 1;
    if (playerClientIndex < 0 || playerClientIndex >= m_nMaxPlayers) {
        VoiceServerDebug("CVoiceGameMgr::ClientCommand: cmd %s from invalid client (%d)\n", args[0], playerClientIndex);
        return true;
    }

    bool bBan = V_stricmp_fast(args[0], "vban") == 0;
    if (bBan && args.ArgC() >= 2) {
        uint32_t mask = 0;
        sscanf(args[1], "%x", &mask);
        uint32_t secondMask = 0;
        sscanf(args[2], "%x", &secondMask);

        g_BanMasks[playerClientIndex].SetDWord(0, mask);
        g_SecondBanMasks[playerClientIndex].SetDWord(0, secondMask);
        VoiceServerDebug("CVoiceGameMgr::ClientCommand: vban (0x%x) (0x%x) from %d\n", mask, secondMask, playerClientIndex);
        return true;
    } else if (V_stricmp_fast(args[0], "VModEnable") == 0 && args.ArgC() >= 2) {
        VoiceServerDebug("CVoiceGameMgr::ClientCommand: VModEnable (%d)\n", !!atoi(args[1]));
        g_PlayerModEnable[playerClientIndex] = !!atoi(args[1]);
        g_bWantModEnable[playerClientIndex] = false;
        return true;
    } else {
        return false;
    }
}
