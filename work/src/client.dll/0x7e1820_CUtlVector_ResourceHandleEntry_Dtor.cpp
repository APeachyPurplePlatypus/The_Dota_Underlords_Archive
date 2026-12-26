// src: destructor of the vector at +0x48 of the object client.dll:0x7c5b40 destroys; each 24-byte element has a strong resource
//      handle at +0x08.
#include "../../include/source2/resource_strong_handle.h"
#include "../../include/source2/tier1/utlvector.h"

// guess: names and resource type
struct ResourceHandleEntry_t {
    uint64_t m_nKey;                                          // +0x00
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hResource; // +0x08
    uint64_t m_nValue;                                        // +0x10
};
static_assert(sizeof(ResourceHandleEntry_t) == 0x18, "ResourceHandleEntry_t size");

template CUtlVector<ResourceHandleEntry_t>::~CUtlVector();
