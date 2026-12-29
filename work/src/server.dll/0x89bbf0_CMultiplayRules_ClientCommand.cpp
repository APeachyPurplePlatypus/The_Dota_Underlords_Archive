// src: RTTI (.?AVCMultiplayRules@@ vtable slot 83 = server.dll:0x89bbf0, 729 B);
//      str ("voicemenu", "achievement_earned", "player", "achievement");
//      public Source SDK game/shared/multiplay_gamerules.cpp CMultiplayRules::ClientCommand.
#include "source2/server_entities.h"
#include "source2/server_multiplayer_player.h"
#include "source2/server_voice_gamemgr.h"
#include "source2/client_command_args.h"
#include "source2/gameeventmanager.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/tier1/checksum_crc.h"

#include <stdlib.h>
#include <string.h>

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy
__declspec(dllimport) char* V_strlower_fast(char* start);                         // src: imp:tier0.dll!V_strlower_fast
}

// src: public Source SDK game/server/player.h ToBasePlayer
static inline CBasePlayer* ToBasePlayer(CBaseEntity* pEntity) {
    if (!pEntity)
        return nullptr;
    return pEntity->IsPlayer() ? static_cast<CBasePlayer*>(pEntity) : nullptr;
}

// src: public Source SDK game/shared/util_shared.h FStrEq
static inline bool FStrEq(const char* sz1, const char* sz2) {
    return (sz1 == sz2 || strcmp(sz1, sz2) == 0);
}

// src: public Source SDK game/server/util.h ENTINDEX
static inline int ENTINDEX(const CBaseEntity* pEnt) {
    CEntityIndex nIndex = pEnt->GetEntityIndex();
    return nIndex.Get();
}

// src: public Source SDK game/server/player.cpp CBasePlayer::GetUserID
static inline int GetUserID(const CBasePlayer* pPlayer) {
    CEntityIndex nIndex = pPlayer->GetEntityIndex();
    return engine->GetPlayerUserId(nIndex.Get() - 1);
}

// src: guess - lowercase current map-name CRC32 helper (inlined into CMultiplayRules::ClientCommand)
static inline CRC32_t ComputeMapNameCRC() {
    CRC32_t crc;
    CRC32_Init(&crc);
    char szMapName[256];
    _V_strncpy(szMapName, gpGlobals->m_pszMapName, sizeof(szMapName));
    V_strlower_fast(szMapName);
    CRC32_ProcessBuffer(&crc, szMapName, (int)strlen(szMapName));
    CRC32_Final(&crc);
    return crc;
}

// server.dll:0x89bbf0 (729 B)
bool CMultiplayRules::ClientCommand(CBaseEntity* pEdict, const CCommand& args) {
    CBasePlayer* pPlayer = ToBasePlayer(pEdict);
    const char* pcmd = args[0];

    if (FStrEq(pcmd, "voicemenu")) {
        if (args.ArgC() < 3)
            return true;

        CBaseMultiplayerPlayer* pMultiPlayer = dynamic_cast<CBaseMultiplayerPlayer*>(pPlayer);
        if (pMultiPlayer) {
            int iMenu = atoi(args[1]);
            int iItem = atoi(args[2]);
            VoiceCommand(pMultiPlayer, iMenu, iItem);
        }
        return true;
    } else if (FStrEq(pcmd, "achievement_earned")) {
        CBaseMultiplayerPlayer* pMPPlayer = static_cast<CBaseMultiplayerPlayer*>(pEdict);
        if (pMPPlayer && pMPPlayer->ShouldAnnounceAchievement()) {
            CRC32_t crc = ComputeMapNameCRC();

            int iPlayerID = GetUserID(pMPPlayer);
            uint16_t uHash = (uint16_t)crc;
            int iAchievement = atoi(args[1]) ^ uHash;
            int iVerify = (uHash ^ iAchievement) ^ iPlayerID;

            if (iVerify == atoi(args[2])) {
                IGameEvent* event = g_pGameEventManager->CreateEvent("achievement_earned");
                if (event) {
                    event->SetInt("player", ENTINDEX(pMPPlayer));
                    event->SetInt("achievement", iAchievement);
                    g_pGameEventManager->FireEvent(event);
                }

                pMPPlayer->OnAchievementEarned(iAchievement);
            }
        }
        return true;
    } else if (pEdict->IsPlayer()) {
        if (GetVoiceGameMgr()->ClientCommand(static_cast<CBasePlayer*>(pEdict), args))
            return true;
    }

    return false;
}
