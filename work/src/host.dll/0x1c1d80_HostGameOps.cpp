// src: host.dll:0x1c1d80 (CInitializeUtils::ResolveMember, 51B),
//      host.dll:0x1c3900..0x1c39c0 (CDACGameManager::RemoveUnderlordBuild, 192B, 3 chunks),
//      host.dll:0x1e57c0..0x1e58be (CDebugDrawQueueMgr::AddCallback, 254B, 5 chunks)
// Reconstructed Source 2 Translation Unit: host game utility methods.
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/host_game_ops.h"

void CInitializeUtils::ResolveMember(const InitUtilsKey_t& key) { // src: host.dll:0x1c1d80 (51B)
    InitUtilsKey_t copy;
    copy.m_nHash = key.m_nHash;
    copy.m_pszName = key.m_pszName;
    m_pResolvedMember = LookupKV3MemberHost(m_pKV3Table, &copy, false);
}

void CDebugDrawQueueMgr::AddCallback(const DebugDrawCallbackEntry_t& cb) { // src: host.dll:0x1e57c0 (254B, 5 chunks)
    m_vecCallbacks.AddToTail(cb);
}

void CDACGameManager::RemoveUnderlordBuild(void* pBuild) { // src: host.dll:0x1c3900 (192B, 3 chunks)
    m_BuildTree.Remove(pBuild);
}
