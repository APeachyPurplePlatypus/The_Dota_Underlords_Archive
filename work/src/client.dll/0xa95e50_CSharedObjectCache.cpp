// src: RTTI GCSDK::CSharedObjectCache, base destructor called by client.dll:0xaa2860.
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/gcsdk_shared_object_type_cache.h"

namespace GCSDK {

// src: guess - the shared vector stores type cache pointers as void*.
static void PurgeTypeCaches(CUtlVector<void*>& caches) {
    for (int i = 0; i < caches.Count(); ++i)
        delete static_cast<CSharedObjectTypeCache*>(caches[i]);
    caches.Purge();
}

CSharedObjectCache::~CSharedObjectCache() {
    PurgeTypeCaches(m_vecTypeCaches);
}

} // namespace GCSDK
