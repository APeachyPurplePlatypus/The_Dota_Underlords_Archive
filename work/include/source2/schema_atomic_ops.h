#pragma once
// src: Source 2 schema system atomic strong-typedef ops dispatcher template
//      host.dll:0x1ee450..0x1eeb44 (MatchID_t, DACLobbyID_t, PlayerSlot_t, DACEquipSubSlot_t,
//                                   DACAbilityID_t, DACPuzzleID_t, DACStreetfightID_t, UnderlordID_t),
//      server.dll:0x431630..0x431c50, client.dll:0x3092f0..0x30d9c0 (3-DLL shared).
// Standalone companion header reusing read-only schema_class_ops.h & entity2_variant_schema.h.

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "schema_class_ops.h"
#include "entity2_variant_schema.h"

struct SchemaAtomicBindCtx_t {
    uint8_t m_OpaquePrefix[0x50]; // RULE-EXCEPTION: filler-member, opaque schema init context prefix before m_pTypeScope at +0x50
    ISchemaSystemTypeScope* m_pTypeScope; // +0x50
};
static_assert(offsetof(SchemaAtomicBindCtx_t, m_pTypeScope) == 0x50, "SchemaAtomicBindCtx_t::m_pTypeScope");

template <typename T>
struct SchemaAtomicTypeStorage {
    static CSchemaType* s_pType;
};
template <typename T>
CSchemaType* SchemaAtomicTypeStorage<T>::s_pType = nullptr;

template <typename T>
struct SchemaStrongHandleBase {
    T m_Value;
    SchemaStrongHandleBase() : m_Value(0) {}
};

template <typename HandleT, int32_t BuiltinTypeId>
void* SchemaAtomicBindingOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        SchemaAtomicBindCtx_t* pCtx = static_cast<SchemaAtomicBindCtx_t*>(pDst);
        SchemaAtomicTypeStorage<HandleT>::s_pType = pCtx->m_pTypeScope->FindType_DeclaredBuiltin(BuiltinTypeId);
        return pDst;
    }
    case 1:
        *static_cast<HandleT*>(pDst) = *static_cast<const HandleT*>(pSrc);
        return pDst;
    case 2:
        return new HandleT;
    case 3:
        static_cast<HandleT*>(pDst)->~HandleT();
        SchemaFreeSized(pDst, sizeof(HandleT));
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pDst) HandleT;
    case 5:
        static_cast<HandleT*>(pDst)->~HandleT();
        return reinterpret_cast<void*>(1);
    case 6:
        return SchemaGetClassBinding(&SchemaClassBindingStorage<HandleT>::s_Binding);
    }
    return nullptr;
}
