// src: public Source SDK game/shared/gamerules.cpp CGameRules::RefreshSkillData;
//      str "skill.cfg" @ 0xf27f70, "exec skill%d.cfg\n" @ 0xf27ef8.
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
