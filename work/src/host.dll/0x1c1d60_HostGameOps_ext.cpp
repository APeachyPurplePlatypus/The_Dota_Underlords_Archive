// src: host.dll:0x1c1d60 (CInitializeUtils::InitDefaultMember, 25B),
//      host.dll:0x1c3800..0x1c38f3 (CDACGameManager::AddChangeHandler, 243B, 5 chunks)
// Reconstructed Source 2 Translation Unit: host game utility methods.
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/host_game_ops.h"

void CInitializeUtils::InitDefaultMember() { // src: host.dll:0x1c1d60 (25B)
    m_pResolvedMember = GetDefaultMember();
}

void CDACGameManager::AddChangeHandler(void* pHandler) { // src: host.dll:0x1c3800 (243B, 5 chunks)
    m_BuildTree.Insert(pHandler);
}
