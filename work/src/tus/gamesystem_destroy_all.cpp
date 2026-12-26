// server.dll:0x3d9dd0 (368 B)
// src: igamesystem.cpp (server.dll:0x3d7f40, str "IGameSystem::Add", uses the same factory map and "Tried to add unknown game system");
//      the caller is the shutdown of CLoopModeGame (server.dll:0x761290). guess: names of the function and the globals
#include "source2/entity_common.h"
#include "source2/base_game_system_factory.h"
#include "source2/tier1/utlstringmap.h"

extern CUtlVector<ActiveGameSystem_t> g_ActiveGameSystems;                        // src: server.dll:0x11f30d8
extern CUtlStringMap<GameSystemEntry> g_GameSystemFactories;                      // src: server.dll:0x11f2fa0
extern CUtlVector<CUtlVector<IGameSystem*>> g_GameSystemListeners;                // src: server.dll:0x1277c40, one list per event

// Destroys the active systems in reverse order and forgets who listens to which event
void DestroyAllGameSystems() {
    for (int i = g_ActiveGameSystems.Count() - 1; i >= 0; i--) {
        IGameSystem* pSystem = g_ActiveGameSystems[i].m_pSystem;
        GameSystemEntry& entry = g_GameSystemFactories.m_Vector[g_GameSystemFactories.m_SymbolTable.Find(pSystem->GetName()).m_Id];
        entry.m_pFactory->DestroyGameSystem(pSystem);
        entry.m_bInitialized = false;
    }
    g_ActiveGameSystems.RemoveAll();
    g_GameSystemListeners.Purge();
}
