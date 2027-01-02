#include "source2/gc_client_system.h"
#include "source2/gcsdk_pbso_p18.h"

extern "C" __declspec(dllimport) void Msg(const char* format, ...);

static void PrintSOCacheOwner(const GCSDK::CGCClientSharedObjectCache* cache, char* owner)
{
    // The console checks +0x39, labeled m_bInitialized in the shared layout.
    Msg(" - %s%s\n", GCSDK::CSOIDProtoHelper::Render(owner, cache->GetOwner()),
        cache->m_bInitialized ? " - Subscribed" : "");
}

// src: guess - shared by the cache list and detailed dump commands
void DumpSOCaches(uint32_t ownerType, const char* typeName, bool dumpContents)
{
    CUtlVectorFixedGrowable<GCSDK::CGCClientSharedObjectCache*, 1> caches;
    g_pGCClientSystem->m_GCClient.GetSOCachesByType(ownerType, caches);
    if (!caches.Count())
        return;

    Msg("%s caches (type %u) - %u\n", typeName, ownerType, caches.Count());
    constexpr const char* divider = "-------------------------------------------------------------------------\n";
    char detailOwner[128];
    char summaryOwner[128];
    for (int i = 0; i < caches.Count(); ++i) {
        auto* cache = caches[i];
        if (dumpContents) {
            Msg(divider);
            PrintSOCacheOwner(cache, detailOwner);
            Msg(divider);
            cache->Dump();
        } else {
            PrintSOCacheOwner(cache, summaryOwner);
        }
    }
}
