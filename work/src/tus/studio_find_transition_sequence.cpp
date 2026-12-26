// server.dll:0xba0c50, client twin (467 B)
// src: public Source SDK 2013 game/shared/animation.cpp (FindTransitionSequence); str "error in transition graph: %s to %s\n"
#include "source2/studio_hdr.h"

extern "C" __declspec(dllimport) void DevMsg(int nLevel, const char* pMsg, ...); // src: imp:tier0.dll!DevMsg

HSequence FindTransitionSequence(const CStudioHdr* pStudioHdr, HSequence hCurrentSequence, HSequence hGoalSequence, int* piDir) {
    if (!pStudioHdr)
        return hGoalSequence;
    if (!pStudioHdr->IsValidSequence(hCurrentSequence))
        return hGoalSequence;
    if (!pStudioHdr->IsValidSequence(hGoalSequence))
        return hGoalSequence;

    int iEndNode = pStudioHdr->EntryNode(hCurrentSequence);
    int iGoalNode = pStudioHdr->EntryNode(hGoalSequence);
    // bail if we're going to or from a node 0
    if (iEndNode == 0 || iGoalNode == 0) {
        *piDir = 1;
        return hGoalSequence;
    }

    // check to see if we should be going forward or backward through the graph
    if (*piDir > 0)
        iEndNode = pStudioHdr->ExitNode(hCurrentSequence);

    // if both sequences are on the same node, just go there
    if (iEndNode == iGoalNode) {
        *piDir = 1;
        return hGoalSequence;
    }

    int iInternNode = pStudioHdr->GetTransition(iEndNode, iGoalNode);
    // if there is no transitional node, just go to the goal sequence
    if (iInternNode == 0)
        return hGoalSequence;

    // look for someone going from the entry node to next node it should hit
    for (HSequence hSequence = pStudioHdr->GetFirstSequence(); hSequence.m_Value != -1; hSequence = pStudioHdr->GetNextSequence(hSequence)) {
        ISequence* pSequence = pStudioHdr->pSeqdesc(hSequence);
        if (pStudioHdr->EntryNode(hSequence) == iEndNode && pStudioHdr->ExitNode(hSequence) == iInternNode) {
            *piDir = 1;
            return hSequence;
        }
        if (pSequence->GetNodeFlags()) {
            if (pStudioHdr->ExitNode(hSequence) == iEndNode && pStudioHdr->EntryNode(hSequence) == iInternNode) {
                *piDir = -1;
                return hSequence;
            }
        }
    }

    // this means that two parts of the node graph are not connected.
    DevMsg(2, "error in transition graph: %s to %s\n", pStudioHdr->pszNodeName(iEndNode), pStudioHdr->pszNodeName(iGoalNode));
    return hGoalSequence;
}
