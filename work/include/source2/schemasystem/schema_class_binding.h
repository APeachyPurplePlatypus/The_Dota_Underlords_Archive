#pragma once
// src: generated per-class schema functions of server.dll / client.dll (census: work/notes/schema-ops-family.md).
//      Every schema-bound class has one "class ops" function `void* (int nOp, void* pDst, const void* pSrc)` stored in
//      its class binding; the op numbers are fixed across the three modules:
//        0  register the schema types of the class's atomic / templated fields (argument = binding init context,
//           type scope at +0x50); present only for classes that have such fields
//        1  copy-assign (*dst = *src); present only for copyable value classes
//        2  heap-construct (new T)            3  heap-destroy (delete)
//        4  construct in place                5  destruct in place (returns 1)
//        6  return the class binding (static binding object, or the virtual Schema_DynamicBinding() of slot 0)
//      The value-class forms (static binding, ops 1..6) are in ../schema_class_ops.h and ../schema_atomic_ops.h;
//      this header adds the forms for polymorphic schema classes (entities, modifiers, game modes: slot 0 =
//      Schema_DynamicBinding, virtual destructor) and the forms with op 0.
//      Template names are guesses (the public SDK only names the function-pointer type); see
//      work/notes/guessed-names.md.

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "schemasystem.h"
#include "../schema_atomic_ops.h" // SchemaAtomicBindCtx_t, SchemaAtomicTypeStorage<T>, SchemaClassBindingStorage<T>, SchemaFreeSized

// Per-class field table (public Source 2 SDK schemasystem.h: SchemaClassFieldData_t, 0x20 B per field). The binding's
// +0x28 points at the table (server value classes: the table sits right behind the static binding object; entity
// classes and client.dll: elsewhere in .data, so5's check work/cal/so5/fld.py); op 0 stores each resolved field type into the
// m_pSchemaType of the field it belongs to, so two fields of the same templated type get two stores
// (server.dll:0x315450 sSpiritInfo: fields 5 and 8, both `CDAC_NPC*`, stores to binding + 0x118 and binding + 0x178;
// 0x0b8550 DACUnderdlordLoadout: field 0, binding + 0x78). The index is the field's position in the schema class.
// guess: storage template name. The older sources of this family spell the same stores through
// SchemaAtomicTypeStorage<FieldType>::s_pType (one store per type); new sources use the field table.
struct SchemaMetadataEntryData_t;
struct SchemaClassFieldData_t {
    const char* m_pszName;                        // +0x00
    CSchemaType* m_pSchemaType;                   // +0x08
    int32_t m_nSingleInheritanceOffset;           // +0x10
    int32_t m_nStaticMetadataCount;               // +0x14
    SchemaMetadataEntryData_t* m_pStaticMetadata; // +0x18
};
static_assert(sizeof(SchemaClassFieldData_t) == 0x20, "SchemaClassFieldData_t size");

template <typename T>
struct SchemaClassFieldStorage {
    static SchemaClassFieldData_t s_Fields[];
};

// Static (class-level) members have their own table (public Source 2 SDK schemasystem.h: SchemaStaticFieldData_t,
// 0x28 B per entry; the binding's +0x30 points at it). Op 0 stores the resolved type of a templated static member
// into its entry: client.dll:0x27e200 C_EnvTimeOfDay2 (entry 0 "sm_pTimeOfDay": pointer to C_EnvTimeOfDay2, table
// 0x10aa480), 0x2fda40 C_BaseEntity (entries 3 and 10 of the table at 0x10ac910). guess: storage template name.
struct SchemaStaticFieldData_t {
    const char* m_pszName;                        // +0x00
    CSchemaType* m_pSchemaType;                   // +0x08
    void* m_pInstance;                            // +0x10
    int32_t m_nStaticMetadataCount;               // +0x18
    SchemaMetadataEntryData_t* m_pStaticMetadata; // +0x20
};
static_assert(sizeof(SchemaStaticFieldData_t) == 0x28, "SchemaStaticFieldData_t size");

template <typename T>
struct SchemaClassStaticFieldStorage {
    static SchemaStaticFieldData_t s_StaticFields[];
};

// Heap / in-place construction helpers (guess names). The class ops call these instead of spelling the new-expressions
// in the switch: with the constructor expanded inside each helper first, both ops 2 and 4 carry the inline constructor
// for every class size (client.dll:0x7f1c40 C_DynamicLight, 0x7f4740 C_EnvDOFController: with `new T` written in the
// switch the larger constructors stay out of line in op 2). Small classes give the same bytes either way.
template <typename T>
inline void* SchemaClassNew() {
    return new T;
}

template <typename T>
inline void* SchemaClassConstruct(void* pDst) {
    return ::new (pDst) T;
}

// Heap destruction helper (guess name; so6 2026-11-29). Op 3 of every value class is `delete p`:
//   trivial destructor               -> sized free only (server.dll:0x3dc5c0 CEffectData);
//   virtual destructor               -> call of the deleting destructor (client.dll:0x5bbc50 C_PlayerState);
//   non-virtual, non-trivial         -> `if (p) { destructor expanded; sized free }` (server.dll:0x1833a0 sGlaiveInfo,
//                                       0x0ba570 DACItemChoiceReward).
// The shipped sized free is the out-of-line `operator delete(void*, size_t)` (server.dll:0xb7f090, client.dll:0xacbeb0),
// so a source that instantiates a Delete form for a class WITHOUT a virtual destructor defines
// SOURCE2_NO_GLOBAL_DELETE before its includes (tier0_memalloc.h then leaves the global deletes out of line).
// As with construction, the destructor is expanded in the helper first, so both op 3 and op 5 carry it inline.
template <typename T>
inline void SchemaClassDelete(T* pObject) {
    delete pObject;
}

// In-place destruction helper (guess name). Same reason: with `p->~T()` spelled in the switch a destructor of the
// size of ~CUtlVector stays out of line in op 5 (server.dll:0x0ba570 DACItemChoiceReward has it expanded in ops 3 and 5).
template <typename T>
inline void SchemaClassDestruct(T* pObject) {
    pObject->~T();
}

// Polymorphic schema class without field types to register (ops 2..6).
// Proof: server.dll:0x17ed20 family (compare-chain dispatch).
template <typename T>
void* SchemaVirtualClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 2:
        return SchemaClassNew<T>();
    case 3:
        delete static_cast<T*>(pDst);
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

// Polymorphic schema class with field types (ops 0, 2..6). T declares
// `static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope*)` (guess name).
// Proof: server.dll:0x43f360 (CItemGenericTriggerHelper), 0x43f4d0 (CItemGeneric).
template <typename T>
void* SchemaVirtualClassOpsWithFieldTypes(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;
        T::Schema_RegisterFieldTypes(pScope);
        return pDst;
    }
    case 2:
        return SchemaClassNew<T>();
    case 3:
        delete static_cast<T*>(pDst);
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

// Copyable value class with field types (ops 0..6, static binding).
// Proof: server.dll:0x0b8640 (CDACUnitState).
template <typename T>
void* SchemaClassBindingOpsWithFieldTypes(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;
        T::Schema_RegisterFieldTypes(pScope);
        return pDst;
    }
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
    case 2:
        return new T;
    case 3:
        static_cast<T*>(pDst)->~T();
        SchemaFreeSized(pDst, sizeof(T));
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pDst) T;
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return SchemaGetClassBinding(&SchemaClassBindingStorage<T>::s_Binding);
    }
    return nullptr;
}

// so7 2026-11-29: ops 2 / 4 of the value-class forms below go through SchemaClassNew<T>() / SchemaClassConstruct<T>()
// like the entity forms: with `new T` spelled in the switch a constructor that makes a call (the server timers report
// each member: server.dll:0x44a6c0 IntervalTimer, 0x44a820 CountdownTimer) stays out of line in op 2. Constructors
// without calls give the same bytes either way (every row recorded on the old spelling re-verified).
// ---- Copyable value classes (ops 1..6, with or without op 0), so5 2026-11-29 -------------------------------------
// The value-class family differs only in how op 3 destroys (destructor + sized free, or `delete` through a virtual
// destructor) and in how op 6 finds the binding (static binding object, or the virtual Schema_DynamicBinding of the
// class, whatever its slot). Static binding + sized free: SchemaClassBindingOps (../schema_class_ops.h) and
// SchemaClassBindingOpsWithFieldTypes above. Template names are guesses (work/notes/guessed-names.md).

// Virtual binding, destructor + sized free (ops 1..6). Proof: client.dll:0x30eb60 family.
template <typename T>
void* SchemaVirtualValueClassOps(int nOp, void* pDst, const void* pSrc) {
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
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

// Virtual binding, destructor + sized free, field types (ops 0..6). Proof: client.dll:0x307bb0 (C_RopeKeyframe::CPhysicsDelegate).
template <typename T>
void* SchemaVirtualValueClassOpsWithFieldTypes(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;
        T::Schema_RegisterFieldTypes(pScope);
        return pDst;
    }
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
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

// Virtual binding, virtual destructor (ops 1..6). Proof: client.dll:0x5bbc50 (C_PlayerState).
template <typename T>
void* SchemaVirtualValueClassDeleteOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
    case 2:
        return SchemaClassNew<T>();
    case 3:
        SchemaClassDelete(static_cast<T*>(pDst));
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<T>(pDst);
    case 5:
        SchemaClassDestruct(static_cast<T*>(pDst));
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

// Virtual binding, virtual destructor, field types (ops 0..6).
template <typename T>
void* SchemaVirtualValueClassDeleteOpsWithFieldTypes(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;
        T::Schema_RegisterFieldTypes(pScope);
        return pDst;
    }
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
    case 2:
        return SchemaClassNew<T>();
    case 3:
        SchemaClassDelete(static_cast<T*>(pDst));
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<T>(pDst);
    case 5:
        SchemaClassDestruct(static_cast<T*>(pDst));
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

// Static binding, virtual destructor (ops 1..6).
template <typename T>
void* SchemaClassBindingDeleteOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
    case 2:
        return SchemaClassNew<T>();
    case 3:
        SchemaClassDelete(static_cast<T*>(pDst));
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<T>(pDst);
    case 5:
        SchemaClassDestruct(static_cast<T*>(pDst));
        return reinterpret_cast<void*>(1);
    case 6:
        return SchemaGetClassBinding(&SchemaClassBindingStorage<T>::s_Binding);
    }
    return nullptr;
}

// Static binding, virtual destructor, field types (ops 0..6).
template <typename T>
void* SchemaClassBindingDeleteOpsWithFieldTypes(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;
        T::Schema_RegisterFieldTypes(pScope);
        return pDst;
    }
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
    case 2:
        return SchemaClassNew<T>();
    case 3:
        SchemaClassDelete(static_cast<T*>(pDst));
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<T>(pDst);
    case 5:
        SchemaClassDestruct(static_cast<T*>(pDst));
        return reinterpret_cast<void*>(1);
    case 6:
        return SchemaGetClassBinding(&SchemaClassBindingStorage<T>::s_Binding);
    }
    return nullptr;
}
