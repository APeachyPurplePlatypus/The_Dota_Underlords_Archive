// src: str "CRadixTrieBase::FindBestMatchingParentNode" @ client.dll:0xcde4d8,
//      str "PanoramaUI" @ client.dll:0xd00b10,
//      RTTI (.?AV?$CRadixTrieBase@UCPickledRadixTrieNode@@VCPickledRadixTrieNodeRef@@@@);
//      verified against client.dll:0xbc0c30 (620 B, 1 chunk, exact-refs).
// Canonical recipe: area=panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <ctype.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/particleslib_radix.h"
#include "source2/tier0/vprof.h"

template <class TNode, class TRef>
typename CRadixTrieBase<TNode, TRef>::MatchResult_t
CRadixTrieBase<TNode, TRef>::FindBestMatchingParentNode(const char* pszInput) const {
    VPROF_BUDGET("CRadixTrieBase::FindBestMatchingParentNode", "PanoramaUI");
    const char* pszCur = pszInput;
    const TNode* pNode = GetNodeBase();

next_level:
    while (*pszCur != '\0') {
        int nChildCount = GetChildCount(pNode);
        for (int i = 0; i < nChildCount; ++i) {
            const TNode* pChild = GetChild(pNode, i);
            const char* pszEdge = GetEdgeText(pChild);
            uint32_t nEdgeLen = static_cast<uint32_t>(static_cast<int>(strlen(pszEdge)));
            if (nEdgeLen == 0)
                continue;
            uint32_t nMatched = 0;
            const char* pInput = pszCur;
            const char* pEdge = pszEdge;
            while (*pInput != '\0' && *pEdge != '\0') {
                char c1 = *pInput;
                char c2 = *pEdge;
                if (tolower(c1) != tolower(c2))
                    break;
                ++pInput;
                ++pEdge;
                ++nMatched;
            }
            if (nMatched > 0) {
                if (nMatched < nEdgeLen) {
                    MatchResult_t partial = { MakeIterator(pChild), static_cast<uint32_t>(pszCur - pszInput), true };
                    return partial;
                }
                if (nMatched == nEdgeLen) {
                    pNode = pChild;
                    pszCur += nMatched;
                    goto next_level;
                }
            }
        }
        break;
    }

    MatchResult_t exact = { MakeIterator(pNode), static_cast<uint32_t>(pszCur - pszInput), false };
    return exact;
}

template class CRadixTrieBase<CPickledRadixTrieNode, CPickledRadixTrieNodeRef>;
