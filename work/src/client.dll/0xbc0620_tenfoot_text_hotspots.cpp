// src: ConCommand "tenfoot_text_hotspots" ("find text autosuggest hot spots") registered at client.dll:0x073210;
//      str "Failed to load\n" @ 0xcddae0, str "(no suggestion)" @ 0xcdda38,
//      str "Completed to %s, %.3f ms elapsed\n" @ 0xcdda48,
//      vtable .?AVCUtlRadixTrie@@ @ 0xcddb30;
//      verified against client.dll:0xbc0620 (682 B, 3 chunks).
// Canonical recipe: area=panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/particleslib_radix.h"
#include "source2/tier1/convar.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);
extern "C" __declspec(dllimport) uint64_t Plat_GetCPUFrequency();

// src: public Source SDK tier0/fasttimer.h (CCycleCount)
struct CCycleCount {
    uint64_t m_Int64;
    void Sample() { m_Int64 = __rdtsc(); }
    double GetMillisecondsF() const {
        return (1000.0 / static_cast<double>(Plat_GetCPUFrequency())) * static_cast<double>(m_Int64);
    }
};

namespace panorama {

ITextInputSuggest* CreateTextInputSuggest(int eLanguage); // src: client.dll:0xbc0b80

// src: client.dll:0xbc0620 (ConCommand callback registered at client.dll:0x073210)
void tenfoot_text_hotspots(const CCommandContext& context, const CCommand& args) {
    ITextInputSuggest* pSuggest = CreateTextInputSuggest(0);
    CUtlRadixTrie trie;
    if (!pSuggest) {
        Msg("Failed to load\n");
        return;
    }

    char szInput[2];
    szInput[1] = '\0';
    for (char c = 'a'; c <= 'z'; ++c) {
        szInput[0] = c;
        CCycleCount start, end, dur;
        start.Sample();
        CUtlSortVector<UtlRadixTrieCandidate_t, CUtlSortVectorUtlRadixTrieCandidateLess> candidates;
        pSuggest->GetCompletions(szInput, &candidates, 10);
        end.Sample();
        dur.m_Int64 = end.m_Int64 - start.m_Int64;
        const char* pszBest = candidates.Count() ? candidates[0].m_szCandidate : "(no suggestion)";
        double flMs = dur.GetMillisecondsF();
        Msg("Completed to %s, %.3f ms elapsed\n", pszBest, flMs);
    }

    delete pSuggest;
}

} // namespace panorama
