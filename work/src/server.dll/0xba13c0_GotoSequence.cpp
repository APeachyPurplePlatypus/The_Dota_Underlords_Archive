// src: server.dll:0xba13c0 (615 B), public Source SDK animation.cpp GotoSequence
//      (uses CStudioHdr::IsValidSequence, EntryNode, ExitNode, GetTransition, GetFirstSequence,
//       GetNextSequence, pSeqdesc, and ISequence::GetNodeFlags).
#include "source2/studio_hdr.h"

bool GotoSequence(
    const CStudioHdr* pstudiohdr,
    HSequence iCurrentSequence,
    float flCurrentCycle,
    float flCurrentRate,
    HSequence iGoalSequence,
    HSequence& iNextSequence,
    float& flCycle,
    int& iDir)
{
    if (!pstudiohdr || !pstudiohdr->IsValidSequence(iCurrentSequence) || !pstudiohdr->IsValidSequence(iGoalSequence))
        return false;

    if (pstudiohdr->EntryNode(iCurrentSequence) == 0 || pstudiohdr->EntryNode(iGoalSequence) == 0)
    {
        iDir = 1;
        flCycle = 0.0f;
        iNextSequence = iGoalSequence;
        return true;
    }

    int iNextNode = pstudiohdr->ExitNode(iCurrentSequence);

    if (pstudiohdr->EntryNode(iCurrentSequence) != pstudiohdr->ExitNode(iCurrentSequence))
    {
        if (flCurrentRate > 0.0f && flCurrentCycle >= 0.999)
        {
            iNextNode = pstudiohdr->ExitNode(iCurrentSequence);
        }
        else if (flCurrentRate < 0.0f && flCurrentCycle <= 0.001)
        {
            iNextNode = pstudiohdr->EntryNode(iCurrentSequence);
        }
        else
        {
            return false;
        }
    }

    if (iNextNode == pstudiohdr->EntryNode(iGoalSequence))
    {
        iDir = 1;
        flCycle = 0.0f;
        iNextSequence = iGoalSequence;
        return true;
    }

    int iTransitionNode = pstudiohdr->GetTransition(iNextNode, pstudiohdr->EntryNode(iGoalSequence));
    if (iTransitionNode == 0)
    {
        iDir = 1;
        flCycle = 0.0f;
        iNextSequence = iGoalSequence;
        return true;
    }

    for (HSequence i = pstudiohdr->GetFirstSequence(); i.m_Value != -1; i = pstudiohdr->GetNextSequence(i))
    {
        ISequence* pSeq = pstudiohdr->pSeqdesc(i);
        if (pstudiohdr->EntryNode(i) == iNextNode && pstudiohdr->ExitNode(i) == iTransitionNode)
        {
            iDir = 1;
            flCycle = 0.0f;
            iNextSequence = i;
            return true;
        }
        if (pSeq->GetNodeFlags() && pstudiohdr->ExitNode(i) == iNextNode && pstudiohdr->EntryNode(i) == iTransitionNode)
        {
            iDir = -1;
            flCycle = 0.999f;
            iNextSequence = i;
            return true;
        }
    }

    return false;
}
