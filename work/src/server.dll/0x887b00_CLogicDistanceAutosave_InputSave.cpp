// src: RTTI (.?AVCLogicDistanceAutosave@@ in server.dll); schema (work/schemas/server.dll.json:
//      CLogicDistanceAutosave sizeof=0x458, base CLogicalEntity @ +0x0);
//      str ("CLogicDistanceAutosave", "InputSave", "SaveThink", "autosave\n");
//      datadesc at server.dll:0x8874f0.
// Reconstructed CLogicDistanceAutosave::InputSave (server.dll:0x887b00, 211 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/engine_server_gc.h"
#include "source2/server_engine_dac_concommands.h"
#include "source2/server_entities.h"

void CLogicDistanceAutosave_SaveThink(); // src: str "SaveThink" server.dll:0x887e60

class CLogicDistanceAutosave : public CLogicalEntity {
public:
    bool CanSave();                              // src: server.dll:0x887970
    void InputSave(inputdata_t& inputdata);      // src: server.dll:0x887b00

    int64_t m_iszTargetEntity;   // +0x440
    float m_flDistanceToPlayer;  // +0x448
    bool m_bForceNewLevelUnit;   // +0x44c
    bool m_bCheckCough;          // +0x44d
    bool m_bThinkDangerous;      // +0x44e
    float m_flDangerousTime;     // +0x450
};
static_assert(offsetof(CLogicDistanceAutosave, m_bForceNewLevelUnit) == 0x44c, "m_bForceNewLevelUnit");
static_assert(offsetof(CLogicDistanceAutosave, m_bThinkDangerous) == 0x44e, "m_bThinkDangerous");
static_assert(offsetof(CLogicDistanceAutosave, m_flDangerousTime) == 0x450, "m_flDangerousTime");
static_assert(sizeof(CLogicDistanceAutosave) == 0x458, "CLogicDistanceAutosave size");

// server.dll:0x887b00 (211 B)
void CLogicDistanceAutosave::InputSave(inputdata_t& inputdata) {
    (void)inputdata;
    if (m_bForceNewLevelUnit) {
        static_cast<ServerEngineCmdDetail::IEntity2SaveRestore*>(
            ServerEngineCmdDetail::g_pSaveEntitySystem->m_pListenerAux)->ClearSaveDir();
    }

    if (CanSave()) {
        g_pEngineServerGC->ServerCommand("autosave\n");
        return;
    }

    m_bThinkDangerous = false;
    SetThink(&CLogicDistanceAutosave_SaveThink, 0.0f, nullptr, nullptr);
    CGlobalVarsBase* pGlobals = gpGlobals;
    float flCurTime = (!pGlobals) ? 0.0f : pGlobals->GetCurTime();
    SetNextThink(flCurTime + 0.3f, nullptr);
}
