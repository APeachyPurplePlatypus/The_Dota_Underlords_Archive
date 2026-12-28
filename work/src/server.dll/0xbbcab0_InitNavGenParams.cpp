// src: str "NavSystem", "NavTileSize", "NavCellSize", "NavCellHeight", "NavRegionMinSize",
//      "NavRegionMergeSize", "NavDetailSampleDistance", "NavDetailSampleMaxError", "NavEdgeMaxLen",
//      "NavEdgeMaxError", "NavVertsPerPoly", "NavSmallAreaOnEdgeRemovalSize", "NavAgentNumHulls",
//      "NavAgentRadius_%d".."NavAgentMaxJumpUpDist_%d" (server.dll:0xbbcab0, 814 B, 5 chunks;
//      caller CNavGameSystem server.dll:0xa038b0 @ 0xa038e8).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include.

#include "source2/navlib_ext.h"
#include "source2/tier1/keyvalues.h"

// src: server.dll:0xbbcab0 (814 B, 5 chunks); guess: name
void InitNavGenParams(KeyValues* pGameInfo) {
    bool bAlreadyInit = g_bNavGenParamsInitialized;
    g_bNavGenParamsDirty = false;
    if (bAlreadyInit || !pGameInfo) {
        return;
    }

    KeyValues* pNavSystem = pGameInfo->FindKey("NavSystem");
    if (pNavSystem) {
        g_DefaultNavGenParams.m_flTileSize = pNavSystem->GetFloat("NavTileSize", g_DefaultNavGenParams.m_flTileSize);
        g_DefaultNavGenParams.m_flCellSize = pNavSystem->GetFloat("NavCellSize", g_DefaultNavGenParams.m_flCellSize);
        g_DefaultNavGenParams.m_flCellHeight = pNavSystem->GetFloat("NavCellHeight", g_DefaultNavGenParams.m_flCellHeight);
        g_DefaultNavGenParams.m_nMinRegionSize = pNavSystem->GetInt("NavRegionMinSize", g_DefaultNavGenParams.m_nMinRegionSize);
        g_DefaultNavGenParams.m_nMergedRegionSize = pNavSystem->GetInt("NavRegionMergeSize", g_DefaultNavGenParams.m_nMergedRegionSize);
        g_DefaultNavGenParams.m_flDetailSampleDistance = pNavSystem->GetFloat("NavDetailSampleDistance", g_DefaultNavGenParams.m_flDetailSampleDistance);
        g_DefaultNavGenParams.m_flDetailSampleMaxError = pNavSystem->GetFloat("NavDetailSampleMaxError", g_DefaultNavGenParams.m_flDetailSampleMaxError);
        g_DefaultNavGenParams.m_nMaxEdgeLength = pNavSystem->GetInt("NavEdgeMaxLen", g_DefaultNavGenParams.m_nMaxEdgeLength);
        g_DefaultNavGenParams.m_flMaxEdgeError = pNavSystem->GetFloat("NavEdgeMaxError", g_DefaultNavGenParams.m_flMaxEdgeError);
        g_DefaultNavGenParams.m_nVertsPerPoly = pNavSystem->GetInt("NavVertsPerPoly", g_DefaultNavGenParams.m_nVertsPerPoly);
        g_DefaultNavGenParams.m_flSmallAreaOnEdgeRemovalSize = pNavSystem->GetFloat("NavSmallAreaOnEdgeRemovalSize", g_DefaultNavGenParams.m_flSmallAreaOnEdgeRemovalSize);
        g_DefaultNavGenParams.m_nHullCount = pNavSystem->GetInt("NavAgentNumHulls", g_DefaultNavGenParams.m_nHullCount);

        for (int i = 0; i < 3; ++i) {
            char szKey[256];
            FormatToBuffer<256>(szKey, "NavAgentRadius_%d", i);
            g_DefaultNavGenParams.m_flHullRadius[i] = pNavSystem->GetFloat(szKey, g_DefaultNavGenParams.m_flHullRadius[i]);
            FormatToBuffer<256>(szKey, "NavAgentHeight_%d", i);
            g_DefaultNavGenParams.m_flHullHeight[i] = pNavSystem->GetFloat(szKey, g_DefaultNavGenParams.m_flHullHeight[i]);
            FormatToBuffer<256>(szKey, "NavAgentMaxClimb_%d", i);
            g_DefaultNavGenParams.m_flHullMaxClimb[i] = pNavSystem->GetFloat(szKey, g_DefaultNavGenParams.m_flHullMaxClimb[i]);
            FormatToBuffer<256>(szKey, "NavAgentMaxSlope_%d", i);
            g_DefaultNavGenParams.m_nHullMaxSlope[i] = pNavSystem->GetInt(szKey, g_DefaultNavGenParams.m_nHullMaxSlope[i]);
            FormatToBuffer<256>(szKey, "NavAgentMaxJumpDownDist_%d", i);
            g_DefaultNavGenParams.m_flHullMaxJumpDownDist[i] = pNavSystem->GetFloat(szKey, g_DefaultNavGenParams.m_flHullMaxJumpDownDist[i]);
            FormatToBuffer<256>(szKey, "NavAgentMaxJumpHorizDistBase_%d", i);
            g_DefaultNavGenParams.m_flHullMaxJumpHorizDistBase[i] = pNavSystem->GetFloat(szKey, g_DefaultNavGenParams.m_flHullMaxJumpHorizDistBase[i]);
            FormatToBuffer<256>(szKey, "NavAgentMaxJumpUpDist_%d", i);
            g_DefaultNavGenParams.m_flHullMaxJumpUpDist[i] = pNavSystem->GetFloat(szKey, g_DefaultNavGenParams.m_flHullMaxJumpUpDist[i]);
        }
    }

    g_bNavGenParamsInitialized = true;
}
