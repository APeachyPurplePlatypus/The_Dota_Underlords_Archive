// The less function of a CUtlRBTree<TeamSharePVS_t, unsigned short>, server.dll:0x84e130 (95 B); guess: name.
// src: the tree is local to the function with the profile name "RecomputePVSInformation" (server.dll:0x84e1c6 stores this function,
//      0x84e8d4 calls the tree's NewNode); stored name of the tree at server.dll:0xf290f0.
// flags: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include "source2/server_team_share_pvs.h"

// Orders by team, then by the number of clusters, then by the clusters themselves.
bool TeamSharePVSLessFunc(const TeamSharePVS_t& lhs, const TeamSharePVS_t& rhs) {
    if (lhs.m_nTeam < rhs.m_nTeam)
        return true;
    if (lhs.m_nTeam > rhs.m_nTeam)
        return false;

    const CUtlVector<uint32_t>& left = lhs.m_pClusters->m_Clusters;
    const CUtlVector<uint32_t>& right = rhs.m_pClusters->m_Clusters;
    if (left.Count() < right.Count())
        return true;
    if (left.Count() > right.Count())
        return false;

    for (int i = 0; i < left.Count(); ++i) {
        if (i >= right.Count())
            break;
        if (left[i] < right[i])
            return true;
        if (left[i] > right[i])
            return false;
    }
    return false;
}
