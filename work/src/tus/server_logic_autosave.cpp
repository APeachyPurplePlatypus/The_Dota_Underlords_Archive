// src: server.dll CLogicAutosave (see the header). Area game.
#include "source2/server_logic_autosave.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/server_engine_dac_concommands.h"

using namespace ServerEngineCmdDetail;

// server.dll:0x886870; Source SDK 2013 game/server/logicentities.cpp
void CLogicAutosave::InputSave(inputdata_t& inputdata) {
    if (m_bForceNewLevelUnit)
        static_cast<IEntity2SaveRestore*>(g_pSaveEntitySystem->m_pListenerAux)->ClearSaveDir();
    engine->ServerCommand("autosave\n");
}
