// src: RTTI (.?AVCGameRulesGameSystem@@ in client.dll, vtable slot 3);
//      public Source SDK game/shared/gamerules_register.cpp (CGameRulesRegister, CreateGameRulesObject);
//      str "CDACGameRules" @ 0xe3d328, "CL" @ 0xd6d9f4,
//      "%s:  CGameRulesGameSystem::GameInit installed game rules\n" @ 0xe89ee0.
// CGameRulesGameSystem::GameInit (client.dll:0x861940, 478 B).
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src.
#include "networkbasetypes.pb.h"
#include "source2/client_game_rules.h"
#include "source2/entity_common.h"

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

    static CGameRulesRegister* s_pHead; // src: client.dll:0x118eab0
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
}

class CGameRulesGameSystem : public CAutoGameSystem {
public:
    void GameInit(const EventGameInit_t& msg) override; // slot 3
};

// client.dll:0x861940 (478 B)
void CGameRulesGameSystem::GameInit(const EventGameInit_t& msg) {
    if (!msg.m_pConfig->is_background_map())
        CreateGameRulesObject("CDACGameRules");

    if (g_pGameRules) {
        g_pGameRules->Init();
        g_pGameRules->GameInit(msg);
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, LS_WARNING))
            LoggingSystem_Log(g_nLogChannelGameRules, LS_WARNING, "%s:  CGameRulesGameSystem::GameInit installed game rules\n", "CL");
    }
}
