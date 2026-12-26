#pragma once
// src: public Source SDK game/shared/voice_gamemgr.h CVoiceGameMgr; the static instance is server.dll:0x11fa7e0.

// How often the voice masks are updated. src: public Source SDK voice_gamemgr.cpp (server.dll:0xfb6180)
#define UPDATE_INTERVAL 0.3

#define VOICE_MAX_PLAYERS 33 // public Source SDK: MAX_PLAYERS

class CBasePlayer;
class IVoiceGameMgrHelper;
struct CCommand;

class CVoiceGameMgr {
public:
    virtual ~CVoiceGameMgr();

    // Sets the helper and the number of players. Expanded in the constructor of CGameRules (server.dll:0x85ca4b)
    bool Init(IVoiceGameMgrHelper* pHelper, int maxClients) {
        m_pHelper = pHelper;
        m_nMaxPlayers = VOICE_MAX_PLAYERS < maxClients ? VOICE_MAX_PLAYERS : maxClients;
        return true;
    }

    // Updates which players can hear which other players.
    void Update(double frametime) {
        // Only update periodically.
        m_UpdateInterval += frametime;
        if (m_UpdateInterval < UPDATE_INTERVAL)
            return;

        UpdateMasks();
    }

    // Called when a client sends a command; true if it was one of the voice manager's.
    bool ClientCommand(CBasePlayer* pPlayer, const CCommand& args); // server.dll:0x98c5f0

private:
    void UpdateMasks(); // server.dll:0x98c7d0

    IVoiceGameMgrHelper* m_pHelper; // +0x08
    int m_nMaxPlayers;              // +0x10
    double m_UpdateInterval;        // +0x18: how long since the last update
};
static_assert(sizeof(CVoiceGameMgr) == 0x20, "CVoiceGameMgr size");

extern CVoiceGameMgr g_VoiceGameMgr; // src: server.dll:0x11fa7e0

// src: public Source SDK voice_gamemgr.cpp
inline CVoiceGameMgr* GetVoiceGameMgr() { return &g_VoiceGameMgr; }
