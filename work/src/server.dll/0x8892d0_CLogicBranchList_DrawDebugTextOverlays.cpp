// src: RTTI CLogicBranchList (server.dll:0x8892d0, 403 B in 3 chunks); str "Branch (%s): %s", "TRUE", "FALSE".
// CLogicBranchList::DrawDebugTextOverlays: one text line per watched logic_branch with its name and value.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w185_logic_branch_list.h"

int32_t CLogicBranchList::DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags)
{
    char szText[512];
    int32_t nOffset = TriggerBase_DrawDebugTextOverlays(this, nOverlayBits, nFlags);
    if ((nOverlayBits & 1u) && (nFlags & 0x4000u))
    {
        for (int i = 0; i < m_LogicBranchList.Count(); i++)
        {
            CLogicBranch* pBranch = static_cast<CLogicBranch*>(EntityFromHandle(m_LogicBranchList[i]));
            if (pBranch)
            {
                V_snprintf(szText, sizeof(szText), "Branch (%s): %s",
                           pBranch->m_pEntity->m_name ? pBranch->m_pEntity->m_name : "",
                           pBranch->m_bInValue ? "TRUE" : "FALSE");
                g_pTriggerEntityTextOverlay->AddEntityText(this, nOffset, szText, 0.0, 255, 255, 255, 255);
                nOffset++;
            }
        }
    }
    return nOffset;
}
