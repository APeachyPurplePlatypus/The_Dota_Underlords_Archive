#pragma once
// Source 2 precache registration blocks WITH resource entries (worker w218).
// Variant of include/w177_precache_register.h (read it for the block layout and evidence): same records and nested
// std::initializer_list model, but the resource entry is built by a constructor from the resource name, its global
// strong handle and the block-reference flag (default false), with the remaining members zeroed by default member
// initializers. With that form the shipped entry store order comes out for one- and two-entry blocks; an aggregate
// entry (w177) schedules the stores differently. Field names are guesses unless marked src.
#include <initializer_list>

#include "../../../include/source2/resource_strong_handle.h" // CStrongHandle<T> with its destructor
struct InfoForResourceTypeIMaterial2;
struct InfoForResourceTypeCTextureBase;
struct InfoForResourceTypeIParticleSystemDefinition;

struct PrecacheResource_t {               // guess: one entry of a precache block (0x28 bytes)
    const char* m_pszName;                // src: str resource paths ("materials/...vmat")
    bool m_bBlockReference;               // guess: 1 on entries that name another block ("PrecacheTest2")
    void* m_pHandle;                      // guess: global resource handle filled by the precache
    const char* m_pszCondition = nullptr; // guess: null in every entry seen
    int m_nFlags = 0;                     // guess: 0 in every entry seen

    // guess: entry without a global handle (resource or, with bBlockReference, another block's name)
    PrecacheResource_t(const char* pszName, bool bBlockReference = false)
    {
        m_pszName = pszName;
        m_bBlockReference = bBlockReference;
        m_pHandle = nullptr;
    }

    // guess: resource entry, the precache fills the handle
    template <class T>
    PrecacheResource_t(const char* pszName, CStrongHandle<T>* pHandle, bool bBlockReference = false)
    {
        m_pszName = pszName;
        m_bBlockReference = bBlockReference;
        m_pHandle = pHandle;
    }
};
static_assert(sizeof(PrecacheResource_t) == 0x28, "PrecacheResource_t");

typedef std::initializer_list<PrecacheResource_t> PrecacheResourceList_t;
typedef std::initializer_list<PrecacheResourceList_t> PrecacheList_t;

struct PrecacheRegister_t {               // guess: registration record of one precache block (0x28 bytes)
    const char* m_pszName;                // src: str "<block>_server" or null
    const char* m_pszManifest;            // src: str "GameSessionManifest_server", "GameStartup", or null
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
