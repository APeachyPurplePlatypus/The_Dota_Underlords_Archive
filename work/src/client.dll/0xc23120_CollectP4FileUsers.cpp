#include "source2/tier1/p4.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*);

// src: guess - CP4File forwards the path, output vector, query limit and script filter.
int CollectP4FileUsers(const char* filename, bool isDirectory, CUtlVector<CUtlString>& users,
                       int limit, bool includeScript) {
    if (!g_pP4)
        return -1;

    const auto& history = g_pP4->GetFileHistory(filename, isDirectory, limit);
    for (int i = 0; i < history.Count(); ++i) {
        if (!includeScript && V_stricmp_fast("script", history[i].m_User.Get()) == 0)
            continue;
        users.AddToTail(history[i].m_User.Get());
    }
    return users.Count();
}
