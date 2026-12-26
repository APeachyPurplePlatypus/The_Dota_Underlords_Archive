// src: str "sv_maxunlag" / "Maximum lag compensation in seconds" (0x7bf60), "sv_lagpushticks" (0x7c0c0); public Source SDK
//      game/server/player_lagcompensation.cpp CLagCompensationManager::StartLagCompensation (its first half)
#include <math.h>
#include "source2/server_entities.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/net_channel_info.h"

extern ConVar sv_maxunlag;     // src: server.dll:0x128a340
extern ConVar sv_lagpushticks; // src: server.dll:0x128a610

inline float clamp(float val, float minVal, float maxVal) { return val > maxVal ? maxVal : (val < minVal ? minVal : val); }

struct UserCmdView_t { // the part of CUserCmd that is read here
    void* m_pReserved;
    int command_number; // +0x08 public SDK name
    int tick_count;     // +0x0c public SDK name
};

inline float GetCurTime(const CGlobalVarsBase* pGlobals) { return !pGlobals ? 0.0f : pGlobals->GetCurTime(); }

class CLagCompensationManager {
public:
    float GetTargetTime(CBasePlayer* player); // guess: name
};

// server.dll:0x8f8520 (317 B)
float CLagCompensationManager::GetTargetTime(CBasePlayer* player) {
    const UserCmdView_t* cmd = static_cast<const UserCmdView_t*>(player->m_pCurrentCommand);

    // correct is the amount of time we have to correct game time
    float correct = 0.0f;
    CEntityIndex nPlayer = player->GetEntityIndex();
    INetChannelInfo* nci = engine->GetPlayerNetInfo(nPlayer.Get());
    if (nci)
        correct = nci->GetLatency(FLOW_OUTGOING);
    correct = clamp(correct, 0.0f, sv_maxunlag.GetFloat());

    // the server time of the user command; when it differs too much the latency is used instead
    float flTargetTime = cmd->tick_count * gpGlobals->m_flTickInterval;
    float deltaTime = correct - (GetCurTime(gpGlobals) - flTargetTime);
    if (fabsf(deltaTime) > 0.2f)
        flTargetTime = GetCurTime(gpGlobals) - correct;

    return flTargetTime + sv_lagpushticks.GetInt() * gpGlobals->m_flTickInterval;
}
