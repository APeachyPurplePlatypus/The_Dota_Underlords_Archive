#pragma once
// Source 2 precache registration blocks (w177).
// src: str "GameSessionManifest_server", "ClientGamePrecache_server", "PrecacheTest_server", ... (server.dll) and
//      "GameSessionManifest_client", "LoopModeGameStartup", "Tracer_global_client", ... (client.dll): each block is a
//      0x28-byte record in .data { block name, manifest/system name, list, __FILE__, __LINE__ } whose list pointer
//      is filled by the translation unit's dynamic initializer from a function-local static list.
// The list is a nested braced list: the static image holds the resource entries, then a one-element array
// holding the [first, last) range of those entries, then the outer [first, last) range (MSVC
// std::initializer_list layout; an empty block keeps a { nullptr, nullptr } inner range).
// Field names below are guesses unless marked src.
#include <initializer_list>

struct ResourceBinding_t;     // src: Source 2 resource system (opaque)
template <class T>
class CStrongHandle {         // src: Source 2 strong resource handle (one binding pointer)
public:
    const ResourceBinding_t* m_pBinding;
};
struct InfoForResourceTypeIMaterial2;
struct InfoForResourceTypeCTextureBase;

struct PrecacheResource_t {               // guess: one entry of a precache block (0x28 bytes)
    const char* m_pszName;                // src: str resource paths ("materials/...vmat") or another block's name
    bool m_bBlockReference;               // guess: 1 on entries that name another block ("PrecacheTest2")
    void* m_pHandle;                      // guess: global resource handle filled by the precache (or null)
    const char* m_pszCondition;           // guess: null in every entry seen
    int m_nFlags;                         // guess: 0 in every entry seen
};
static_assert(sizeof(PrecacheResource_t) == 0x28, "PrecacheResource_t");

typedef std::initializer_list<PrecacheResource_t> PrecacheResourceList_t;
typedef std::initializer_list<PrecacheResourceList_t> PrecacheList_t;

struct PrecacheRegister_t {               // guess: registration record of one precache block (0x28 bytes)
    const char* m_pszName;                // src: str "<block>_server" / "<block>_client"
    const char* m_pszManifest;            // src: str "GameSessionManifest_server", "GameStartup", "LoopModeGameStartup", or null
    const PrecacheList_t* m_pList;        // filled at dynamic initialization
    const char* m_pszFile;                // src: str __FILE__ of the shipped build
    int m_nLine;                          // __LINE__ of the block
};
static_assert(sizeof(PrecacheRegister_t) == 0x28, "PrecacheRegister_t");

inline PrecacheRegister_t* RegisterPrecacheList(PrecacheRegister_t* pRegister, const PrecacheList_t* pList)
{
    pRegister->m_pList = pList;
    return pRegister;
}
