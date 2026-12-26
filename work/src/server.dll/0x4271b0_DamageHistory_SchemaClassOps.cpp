// src: schema CBaseCombatCharacter::DamageHistory (sizeof 0x18, rva 0x1164e80, fields team +0x00, interval +0x08);
//      server.dll:0x4271b0 (356 B): SchemaClassOps for DamageHistory
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

template <typename T>
void* SchemaValueClassBindingOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
    case 2:
        return SchemaClassNew<T>();
    case 3:
        static_cast<T*>(pDst)->~T();
        SchemaFreeSized(pDst, sizeof(T));
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<T>(pDst);
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return SchemaGetClassBinding(&SchemaClassBindingStorage<T>::s_Binding);
    }
    return nullptr;
}

template void* SchemaValueClassBindingOps<DamageHistory>(int, void*, const void*);
