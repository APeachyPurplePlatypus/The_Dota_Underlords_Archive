// src: RTTI .?AVC_GameRules@@ (client.dll vtable 0xe8bea8), .?AVC_MultiplayRules@@ (vtable 0xe8b908);
//      str "%s:  CGameRules::CGameRules constructed\n" @ 0xe89eb0, "... destructed\n" @ 0xe8a0a8;
//      Source SDK gamerules.cpp / multiplay_gamerules.cpp
//   C_GameRules deleting destructor (0x861e10, 121 B), C_MultiplayRules deleting destructor (0x867340, 179 B),
//   C_MultiplayRules factory (0x867400, 150 B)
// Build scope: /GL LTCG group. g_pGameRules (client.dll:0x118eac0) and the "Client" logging channel (0x115ac8c) are
// module-internal globals whose address is not taken, so the stores of the vtable pointer cannot alias them.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_multiplay_rules.h"
#include "source2/entity_common.h"

struct LoggingChannelColor { // tier0 Color, passed by value
    unsigned char r, g, b, a;
    LoggingChannelColor(int red, int green, int blue, int alpha)
        : r(static_cast<unsigned char>(red)), g(static_cast<unsigned char>(green)), b(static_cast<unsigned char>(blue)), a(static_cast<unsigned char>(alpha)) {}
};
extern "C" __declspec(dllimport) int LoggingSystem_RegisterLoggingChannel(
    const char* pName, void (*pfnRegisterTags)(int), int nFlags, int nSeverity, LoggingChannelColor color);

// dynamic initializer: client.dll:0x046820
int g_nLogChannelGameRules = LoggingSystem_RegisterLoggingChannel("Client", nullptr, 0, 2, LoggingChannelColor(0xb4, 0xff, 0x00, 0xff));

C_GameRules* g_pGameRules = nullptr;

C_GameRules::C_GameRules()
{
    g_pGameRules = this;
    if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, LS_MESSAGE))
        LoggingSystem_Log(g_nLogChannelGameRules, LS_MESSAGE, "%s:  CGameRules::CGameRules constructed\n", "CL");
}

// client.dll:0x861e10 (121 B)
C_GameRules::~C_GameRules()
{
    g_pGameRules = nullptr;
    if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, LS_WARNING))
        LoggingSystem_Log(g_nLogChannelGameRules, LS_WARNING, "%s:  CGameRules::CGameRules destructed\n", "CL");
}

// client.dll:0x861b20 (132 B), the reader of g_pGameRules in this group; recorded from
// work/src/client.dll/0x861b20_CGameRulesGameSystem_GameShutdown.cpp
class CGameRulesGameSystem : public CAutoGameSystem {
public:
    void GameShutdown(const EventGameShutdown_t& msg) override; // slot 4
};

void CGameRulesGameSystem::GameShutdown(const EventGameShutdown_t& msg)
{
    if (g_pGameRules) {
        g_pGameRules->Unk_12();
        g_pGameRules->Unk_24();
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, LS_WARNING))
            LoggingSystem_Log(g_nLogChannelGameRules, LS_WARNING, "%s:  CGameRulesGameSystem::GameShutdown uninstalled game rules\n", "CL");
        delete g_pGameRules;
        g_pGameRules = nullptr;
    }
}

// client.dll:0x867340 (179 B, deleting destructor)
C_MultiplayRules::~C_MultiplayRules()
{
}

// client.dll:0x867400 (150 B); Source SDK REGISTER_GAMERULES_CLASS creation function, listed at client.dll:0x10bebe8
void CreateGameRules_C_MultiplayRules()
{
    new C_MultiplayRules;
}
