// src: RTTI (.?AVCNetworkedIKProceduralTargetContext@@), schema CNetworkedIKProceduralTargetContext (sizeof 0x40);
//      server.dll:0x4466a0 (192 B): SchemaClassOps for CNetworkedIKProceduralTargetContext
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/networked_ik_target_context.h"
#include "source2/schemasystem/schema_class_binding.h"

template <typename T>
void* SchemaVirtualValueClassNullCheckOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
    case 2:
        return SchemaClassNew<T>();
    case 3:
        if (pDst) {
            static_cast<T*>(pDst)->~T();
            SchemaFreeSized(pDst, sizeof(T));
        }
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<T>(pDst);
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

template void* SchemaVirtualValueClassNullCheckOps<CNetworkedIKProceduralTargetContext>(int, void*, const void*);
