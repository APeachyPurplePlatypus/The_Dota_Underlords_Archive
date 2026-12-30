#include "source2/source1_legacy_game_event_system.h"

extern CGameEventManager s_GameEventManager; // src: client.dll:0x10b3050

// src: guess - registered for CMsgSource1LegacyGameEventList at client.dll:0x70c500.
bool CSource1LegacyGameEventGameSystem::OnSource1LegacyGameEventList(const CMsgSource1LegacyGameEventList& msg) {
    s_GameEventManager.ParseEventList(msg);
    return true;
}
