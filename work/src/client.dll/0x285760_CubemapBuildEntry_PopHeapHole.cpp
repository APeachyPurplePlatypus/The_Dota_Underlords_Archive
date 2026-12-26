// src: str "_buildcubemaps", "env_cubemap", "env_cubemap_box", "env_combined_light_probe_volume" in caller
//      client.dll:0x26f7ac; MSVC <algorithm> std::_Pop_heap_hole_by_index for 0x428-byte cubemap entry struct
//      sorted by int32 array index (+0x20). Compiler-generated operator= copies field-by-field via Vector::operator=.
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"

// src: guess - cubemap build record sorted in client.dll:0x26f7ac ("_buildcubemaps")
struct CubemapBuildEntry_t {
    Vector m_vOrigin;          // +0x000
    Vector m_vAngles;          // +0x00c
    int32_t m_nSize;           // +0x018
    int32_t m_nFlags;          // +0x01c
    int32_t m_nArrayIndex;     // +0x020
    bool m_bHasMipMaps;        // +0x024
    char m_szTextureName[512]; // +0x025
    char m_szOutputPath[512];  // +0x225
};
static_assert(offsetof(CubemapBuildEntry_t, m_nArrayIndex) == 0x20, "m_nArrayIndex");
static_assert(sizeof(CubemapBuildEntry_t) == 0x428, "CubemapBuildEntry_t size");

struct CubemapBuildEntryLess {
    bool operator()(const CubemapBuildEntry_t& lhs, const CubemapBuildEntry_t& rhs) const {
        return lhs.m_nArrayIndex < rhs.m_nArrayIndex;
    }
};

// src: guess - explicit std::sort instantiation for CubemapBuildEntry_t
void SortCubemapBuildEntries(CubemapBuildEntry_t* pFirst, CubemapBuildEntry_t* pLast) {
    std::sort(pFirst, pLast, CubemapBuildEntryLess{});
}
