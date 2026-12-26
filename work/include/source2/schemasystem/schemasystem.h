#pragma once
// src: Source 2 schema system interfaces as seen from the game modules (server.dll / client.dll / host.dll).
//      Slots come from the calls in the generated schema functions (per-class "register field types" bodies:
//      census in work/notes/schema-ops-family.md) and from Entity2_InitVariantSchemaTypes (server.dll:0xb3e8e0,
//      client.dll:0xa6ff40). Method order 5..16 agrees with the public Source 2 SDK CSchemaSystemTypeScope
//      (Type_Builtin, Type_Ptr, Type_Atomic, Type_Atomic_T, Type_Atomic_CollectionOfT, Type_Atomic_TT,
//      Type_Atomic_I, Type_DeclaredClass, Type_DeclaredEnum, Type_FixedArray, Type_FixedArray_Multidimensional,
//      Type_Bitfield); the FindType_ spellings of slots 5..8 and 12 were already in use by recorded sources and
//      are kept. This is the one definition of ISchemaSystemTypeScope / ISchemaSystem (entity2_variant_schema.h
//      includes this file; schema_query_g13.h's ISchemaBindingRegistry is the same interface under an older
//      stand-in name).

#include <stddef.h>
#include <stdint.h>

class CSchemaType;
struct CSchemaClassBinding;

// src: RTTI .?AVISchemaCollectionManipulator@@ (base of the 73 `CSchemaUtlVectorManipulator<...>` vtables of
//      server.dll, 6 slots each, e.g. 0xc8daa0, 0xc99920). The address of a static manipulator object is the last
//      argument of slot 9 (FindType_AtomicCollectionOfT).
// guess: slot names, after the public Source 2 SDK enum SchemaCollectionManipulatorAction_t (GET_COUNT, GET_ELEMENT,
//        SWAP, INSERT_BEFORE, REMOVE_MULTIPLE, SET_COUNT), which lists the same six operations in the same order;
//        signatures from the bodies (server.dll:0xa1280, 0xa1270, 0xc2570, 0xc2560, 0xa11d0, 0xc2540).
class ISchemaCollectionManipulator {
public:
    virtual int GetCount(void* pCollection) = 0;                                // slot 0
    virtual void* GetElement(void* pCollection, int nIndex) = 0;                // slot 1
    virtual void Swap(void* pCollection, int nIndexA, int nIndexB) = 0;         // slot 2
    virtual void InsertBefore(void* pCollection, int nIndex, int nCount) = 0;   // slot 3
    virtual void RemoveMultiple(void* pCollection, int nIndex, int nCount) = 0; // slot 4
    virtual void SetCount(void* pCollection, int nCount) = 0;                   // slot 5
};

// src: RTTI .?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@PEAVCDAC_NPC@@V?$CUtlMemory@PEAVCDAC_NPC@@H@@@@PEAVCDAC_NPC@@@@
//      (two template arguments: the vector type and its element type) : ISchemaCollectionManipulator; one static
//      object per vector type that is a schema field (e.g. server.dll .data 0x1138300 for CUtlVector<CUtlSymbolLarge>,
//      passed by CPointClientUIWorldPanel's op 0).
// The six member bodies (each forwards to the CUtlVector member) are in schema_utlvector_manipulator.h, not here:
// a class description only needs the address of s_Manipulator, and several vector types that appear in recorded
// class descriptions are still layout stand-ins without the CUtlVector members (tier1_containers.h
// CUtlVectorFixedGrowable). A translation unit that includes the bodies gets the six functions of every
// manipulator it names, as the shipped modules have them.
template <class VECTOR, class ELEMENT>
class CSchemaUtlVectorManipulator : public ISchemaCollectionManipulator {
public:
    int GetCount(void* pCollection) override;
    void* GetElement(void* pCollection, int nIndex) override;
    void Swap(void* pCollection, int nIndexA, int nIndexB) override;
    void InsertBefore(void* pCollection, int nIndex, int nCount) override;
    void RemoveMultiple(void* pCollection, int nIndex, int nCount) override;
    void SetCount(void* pCollection, int nCount) override;

    static CSchemaUtlVectorManipulator s_Manipulator; // guess: name / placement of the static instance
};
template <class VECTOR, class ELEMENT>
CSchemaUtlVectorManipulator<VECTOR, ELEMENT> CSchemaUtlVectorManipulator<VECTOR, ELEMENT>::s_Manipulator;

// src: public Source 2 SDK schematypes.h SchemaBuiltinType_t; the ids seen in server.dll op-0 bodies fit it
//      (10 = uint64 for the CEntityOutputTemplate<uint64> of CSoundEventEntity::m_onGUIDChanged, server.dll:0x95cc80)
enum SchemaBuiltinType_t {
    SCHEMA_BUILTIN_TYPE_INVALID = 0,
    SCHEMA_BUILTIN_TYPE_VOID,
    SCHEMA_BUILTIN_TYPE_CHAR,
    SCHEMA_BUILTIN_TYPE_INT8,
    SCHEMA_BUILTIN_TYPE_UINT8,
    SCHEMA_BUILTIN_TYPE_INT16,
    SCHEMA_BUILTIN_TYPE_UINT16,
    SCHEMA_BUILTIN_TYPE_INT32,
    SCHEMA_BUILTIN_TYPE_UINT32,
    SCHEMA_BUILTIN_TYPE_INT64,
    SCHEMA_BUILTIN_TYPE_UINT64,
    SCHEMA_BUILTIN_TYPE_FLOAT32,
    SCHEMA_BUILTIN_TYPE_FLOAT64,
    SCHEMA_BUILTIN_TYPE_BOOL,
};

class ISchemaSystemTypeScope {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual CSchemaType* FindType_DeclaredBuiltin(int32_t eBuiltin) = 0;                                             // slot 5 (+0x28) SDK Type_Builtin
    virtual CSchemaType* FindType_Ptr(CSchemaType* pElementType) = 0;                                                // slot 6 (+0x30) SDK Type_Ptr
    virtual CSchemaType* FindType_Atomic(const char* pszName, uint16_t nSize, uint8_t nAlign) = 0;                   // slot 7 (+0x38) SDK Type_Atomic
    virtual CSchemaType* FindType_AtomicT(const char* pszName, uint16_t nSize, uint8_t nAlign, CSchemaType* pArg) = 0; // slot 8 (+0x40) SDK Type_Atomic_T
    // slot 9 (+0x48) SDK Type_Atomic_CollectionOfT: "CUtlVector" etc.; server.dll:0x959cd0 / client.dll:0x89b690
    virtual CSchemaType* FindType_AtomicCollectionOfT(const char* pszName, uint16_t nSize, uint8_t nAlign,
                                                      uint16_t nElementSize, CSchemaType* pElementType,
                                                      ISchemaCollectionManipulator* pManipulator) = 0;
    // slot 10 (+0x50) SDK Type_Atomic_TT (two template arguments; server.dll:0x211f10). guess: argument list
    virtual CSchemaType* FindType_AtomicTT(const char* pszName, uint16_t nSize, uint8_t nAlign, CSchemaType* pArg1,
                                           CSchemaType* pArg2) = 0;
    // slot 11 (+0x58) SDK Type_Atomic_I (integer template argument). guess: argument list
    virtual CSchemaType* FindType_AtomicI(const char* pszName, uint16_t nSize, uint8_t nAlign, int32_t nArg) = 0;
    virtual CSchemaType* FindType_DeclaredClass(const char* pszName) = 0;                                            // slot 12 (+0x60) SDK Type_DeclaredClass
    virtual CSchemaType* FindType_DeclaredEnum(const char* pszName) = 0;                                             // slot 13 (+0x68) SDK Type_DeclaredEnum
    // slot 14 (+0x70) SDK Type_FixedArray: server.dll:0x447080 (CSound[128]: count 0x80, element size 0x34, align 4)
    virtual CSchemaType* FindType_FixedArray(CSchemaType* pElementType, int32_t nElementCount, uint16_t nElementSize,
                                             uint8_t nElementAlign) = 0;
    virtual void v15() = 0;                                                                                          // slot 15 (+0x78) SDK Type_FixedArray_Multidimensional; no caller found
    // slot 16 (+0x80): no explicit argument at any of the ten call sites of both modules (server.dll 0xb5080, 0x427ce0,
    // 0x6e9ca0; client.dll 0x29e4f0, 0x2f9d30, 0x2f9f00 x2, 0x2fa9e0, 0x2fea30, 0x2fecb0: `mov rcx,scope; mov rax,[rcx];
    // call [rax+0x80]`); the fields registered through it are containers the schema does not describe (so5's census).
    // guess: name kept from the SDK slot order (Type_Bitfield); it is not a bit-count call here.
    virtual CSchemaType* FindType_Bitfield() = 0;
};

class ISchemaSystem {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual ISchemaSystemTypeScope* FindTypeScopeForModule(const char* pszModule) = 0; // slot 12 (+0x60)
};

extern ISchemaSystem* g_pSchemaSystem; // src: server.dll:0x1254350, client.dll
