// src: imp:tier0.dll!V_atoi, imp:tier0.dll!V_stricmp_fast (client.dll:0x635da0);
//      public tier1 CUtlHashMapLarge<uint16_t, T> linear lookup by name or numeric ID.
//      guess - struct DACRegistryEntry_t, global g_mapDACRegistry, function FindDACRegistryEntry.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlhashmaplarge.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pStr);
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

struct DACRegistryEntry_t {
    uint16_t m_nID;       // +0x00 (read by caller client.dll:0x641437)
    const char* m_pszName;// +0x08 (matched by V_stricmp_fast in 0x635df6)
    int32_t m_nType;      // +0x10 (compared against 1 in caller 0x64142b)
    int32_t m_nFlags;     // +0x14
};
static_assert(sizeof(DACRegistryEntry_t) == 0x18, "DACRegistryEntry_t size");
static_assert(offsetof(DACRegistryEntry_t, m_pszName) == 0x08, "DACRegistryEntry_t::m_pszName");

extern CUtlHashMapLarge<uint16_t, DACRegistryEntry_t> g_mapDACRegistry; // src: client.dll:0x1155470

// client.dll:0x635da0 (186 B)
DACRegistryEntry_t* FindDACRegistryEntry(const char* pszNameOrId) {
    int nId = V_atoi(pszNameOrId);
    for (int i = 0; i < g_mapDACRegistry.MaxElement(); ++i) {
        if (g_mapDACRegistry.IsValidIndex(i)) {
            if (V_stricmp_fast(pszNameOrId, g_mapDACRegistry.Element(i).m_pszName) == 0 ||
                g_mapDACRegistry.Key(i) == nId) {
                return &g_mapDACRegistry.Element(i);
            }
        }
    }
    return nullptr;
}
