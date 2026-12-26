// src: public Source SDK game/shared/gamerules_register.cpp (CGameRulesRegister, CreateGameRulesObject). Names after the SDK.
#define GAME_DLL
#include "networkbasetypes.pb.h"
#include "source2/server_gamerules_system.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast

#define GAMERULES_REGISTER_CPP "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\gamerules_register.cpp"

struct EventGameInit_t {
    const CSVCMsg_GameSessionConfiguration* m_pConfig; // +0x00 public SDK
};

class CGameRulesRegister {
public:
    typedef void (*CREATEGAMERULESFN)();

    void CreateGameRules() { m_pFn(); }
    static CGameRulesRegister* FindByName(const char* pName) {
        for (CGameRulesRegister* pCur = s_pHead; pCur; pCur = pCur->m_pNext) {
            if (V_stricmp_fast(pName, pCur->m_pClassName) == 0)
                return pCur;
        }
        return nullptr;
    }

    const char* m_pClassName;
    CREATEGAMERULESFN m_pFn;
    CGameRulesRegister* m_pNext;

    static CGameRulesRegister* s_pHead; // src: server.dll:0x12b62b0
};

inline void CreateGameRulesObject(const char* pClassName) {
    // Delete the old game rules object.
    if (g_pGameRules) {
        delete g_pGameRules;
        g_pGameRules = nullptr;
    }

    // Create a new game rules object.
    CGameRulesRegister* pReg = CGameRulesRegister::FindByName(pClassName);
    if (!pReg)
        UTL_ERROR(GAMERULES_REGISTER_CPP, 59, "CreateGameRulesObject", "InitGameRules: missing gamerules class '%s' on the server", pClassName);

    pReg->CreateGameRules();
    if (!g_pGameRules)
        UTL_ERROR(GAMERULES_REGISTER_CPP, 64, "CreateGameRulesObject", "InitGameRules: game rules entity (%s) not created", pClassName);

    g_pGameRules->CreateCustomNetworkStringTables();
}

// server.dll:0x85c3a0 (494 B)
void CGameRulesGameSystem::GameInit(const EventGameInit_t& msg) {
    if (!msg.m_pConfig->is_background_map())
        CreateGameRulesObject("CDACGameRules");

    if (g_pGameRules) {
        g_pGameRules->Init();
        g_pGameRules->GameInit(msg);
        if (LoggingSystem_IsChannelEnabled(LOG_GAMERULES_SYS, LS_WARNING))
            LoggingSystem_Log(LOG_GAMERULES_SYS, LS_WARNING, "%s:  CGameRulesGameSystem::GameInit installed game rules\n", "SV");
    }
}
