#pragma once
// Variant (worker w183) for tables whose +0x38 slot holds enum type names: identical to w183_datadesc.h
// except that +0x38 is declared untyped. In the shipped tables this slot holds the embedded datamap_t of
// FIELD_EMBEDDED entries AND, for entries flagged 0x100000 on enum members, the enum's type name string
// (w170's finding, include/w170_datadesc.h on the server). One aggregate initializer must accept both kinds of
// pointer. guess: the real Source 2 declaration (a union or a void pointer) and member name are unknown.
// Only tables that carry an enum type name use this header (the code of the other tables is the same with
// either declaration; checked on 21 server tables).
// src: public/datamap.h (Source data description / prediction tables), client.dll copy of the layout
//      that server.dll's initializers gave (work/src/server.dll/include/w160_datadesc.h), checked against
//      client.dll's own initializers (first ones: client.dll 0x03a2a0 SPAWNGROUP_HEADER, 0x600c80
//      C_BaseModelEntity prediction table). Own header (worker w183): w171's include/w171_datadesc.h with the
//      members at +0x48 and +0x50 corrected to Source 1's `int flatOffset[TD_OFFSET_COUNT]; unsigned short
//      flatGroup;` (see work/src/server.dll/include/w183_datadesc.h for the evidence: the 0x7ae070 stores
//      qword [+0x44] / dword [+0x4c] / word [+0x50], and the shipped register allocation of the tables parked
//      as "constant 1 in rcx vs rdx", which only the int array reproduces).
//
// typedescription_t (stride 0x68, Source 1 member order):
//   +0x00 field type (u8)        +0x08 C++ member name    +0x10 member offset    +0x14 element count (u16)
//   +0x18 flags                  +0x20 external (map/input) name                 +0x28 save/restore ops
//   +0x30 input function (pointer to member of C_BaseEntity)                     +0x38 embedded datamap
//   +0x40 size in bytes (i32)    +0x44 tolerance (f32: prediction tables store per-field tolerances here)
//   +0x48 flatOffset[2] (i32 x2) +0x50 flatGroup (u16)
//   +0x58 prediction copy ops: client prediction tables store the address of a function-local static
//         CReferencedFieldPredictionCopyDataOps<...> here (RTTI: base CDefPredictionCopyOps, interface
//         IPredictionCopyOps).  +0x60 pointer-sized member every shipped table leaves null (name unknown).
// datamap_t: +0x00 dataDesc, +0x08 dataNumFields, +0x10 dataClassName, +0x18 baseMap.
//
// Two initializer shapes share this layout in client.dll:
//  - BEGIN_DATADESC: the base map is assigned inside the initializer before the guard (as on the server);
//  - BEGIN_PREDICTION_DATA: the base map is part of the static m_PredMap definition (constant data) and
//    the initializer only fills the array and sets dataNumFields / dataDesc.
// In both, element 0 of the function-local static array is the empty FIELD_VOID entry,
// `dataNumFields = ARRAYSIZE - 1` and `dataDesc = &array[1]`, and the static data holds element 0 and
// element 1 up to its first initializer that is not a constant expression (see w160's note
// work/notes/datadesc-family-w160.md; DataDescFlags / DataDescFieldSize model those steps).

#include <stddef.h>
#include <stdint.h>

struct inputdata_t;
struct datamap_t;

// src: RTTI ISaveRestoreOps (interface of the save/restore ops objects stored at +0x28)
class ISaveRestoreOps;
// src: RTTI IPredictionCopyOps (interface of the prediction copy ops objects stored at +0x58)
class IPredictionCopyOps;

class CEntityInstance {
public:
    virtual ~CEntityInstance();
};

class C_BaseEntity : public CEntityInstance {
public:
    static datamap_t m_DataMap;
    static datamap_t m_PredMap;
};

typedef void (C_BaseEntity::*inputfunc_t)(inputdata_t& data);

enum fieldtype_t : uint8_t {
    FIELD_VOID = 0,
};

// Source 1 datamap.h: offsets of a field in the normal and the packed (flattened) layout.
enum {
    TD_OFFSET_NORMAL = 0,
    TD_OFFSET_PACKED = 1,
    TD_OFFSET_COUNT,
};

// guess: the real spelling of the non-constant steps is unknown (see w160's note).
inline int32_t DataDescFlags(int32_t nFlags) {
    return nFlags;
}
inline int32_t DataDescFieldSize(int32_t nBytes) {
    return nBytes;
}

struct typedescription_t {
    fieldtype_t fieldType;                     // +0x00
    const char* fieldName;                     // +0x08
    int32_t fieldOffset;                       // +0x10
    uint16_t fieldSize;                        // +0x14
    int32_t flags;                             // +0x18
    const char* externalName;                  // +0x20
    ISaveRestoreOps* pSaveRestoreOps;          // +0x28
    inputfunc_t inputFunc;                     // +0x30
    const void* td;                            // +0x38 embedded datamap_t*, or an enum type name (see above)
    int32_t fieldSizeInBytes;                  // +0x40
    float fieldTolerance;                      // +0x44
    int32_t flatOffset[TD_OFFSET_COUNT];       // +0x48
    uint16_t flatGroup;                        // +0x50
    IPredictionCopyOps* pPredictionCopyOps;    // +0x58 guess: name (type from RTTI)
    void* pReserved60;                         // +0x60 guess: always null in shipped tables
};
static_assert(sizeof(typedescription_t) == 0x68, "typedescription_t size");
static_assert(offsetof(typedescription_t, inputFunc) == 0x30, "typedescription_t::inputFunc");
static_assert(offsetof(typedescription_t, fieldSizeInBytes) == 0x40, "typedescription_t::fieldSizeInBytes");
static_assert(offsetof(typedescription_t, flatOffset) == 0x48, "typedescription_t::flatOffset");
static_assert(offsetof(typedescription_t, flatGroup) == 0x50, "typedescription_t::flatGroup");
static_assert(offsetof(typedescription_t, pPredictionCopyOps) == 0x58, "typedescription_t::pPredictionCopyOps");

struct datamap_t {
    typedescription_t* dataDesc;         // +0x00
    int32_t dataNumFields;               // +0x08
    const char* dataClassName;           // +0x10
    datamap_t* baseMap;                  // +0x18
};
static_assert(sizeof(datamap_t) == 0x20, "datamap_t size");
