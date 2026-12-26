// src: RTTI - server.dll:0x813400, CGameSystemReallocatingFactory<CCommentarySystem, CCommentarySystem>
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_commentary_system.h"

// src: guess - initializes both vectors before resetting the node count and saved settings.
CCommentarySystem::CCommentarySystem()
{
    m_iCommentaryNodeCount = 0;
    m_pkvSavedModifications = nullptr;
}

template CCommentarySystem* CGameSystemReallocatingFactory<CCommentarySystem>::CreateGameSystem();
