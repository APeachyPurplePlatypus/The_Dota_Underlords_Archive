// src: public Source SDK game/shared/multiplay_gamerules.cpp CMultiplayRules::RefreshSkillData;
//      RTTI CMultiplayRules vtable slot 49 (+0x188);
//      str "skill.cfg" @ 0xf27f70, "exec skill%d.cfg\n" @ 0xf27ef8, "sk_suitcharger" @ 0xf54170.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_convar_ref.h"
#include "source2/server_multi_source.h"
#include "source2/server_trigger_toggle_save.h"
#include "source2/tier1/utlstring.h"

extern ConVar skill; // src: server.dll:0x1283280 (m_pParent @ 0x12832b8)

// server.dll:0x85d340 (206 B)
void CGameRules::RefreshSkillData(bool forceUpdate) {
    IGlobalStateManager* pGlobalState = &g_GlobalStateManager;
    if (!forceUpdate) {
        if (pGlobalState->GetIndex("skill.cfg") >= 0) {
            return;
        }
    }

    pGlobalState->AddEntity("skill.cfg", gpGlobals->m_pszMapName, 1);

    SetSkillLevel(skill.GetInt());

    CUtlString szExec;
    szExec.Format("exec skill%d.cfg\n", GetSkillLevel());
    g_pToggleSaveEngineServer->ServerCommand(szExec.Get());
}

// server.dll:0x8999c0 (348 B)
void CMultiplayRules::RefreshSkillData(bool forceUpdate) {
    CGameRules::RefreshSkillData(forceUpdate);

    static ConVarRef sk_suitcharger("sk_suitcharger", true);
    if (sk_suitcharger.IsValid()) {
        sk_suitcharger.SetValue(30);
    }
}
