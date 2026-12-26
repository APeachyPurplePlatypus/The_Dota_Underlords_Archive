#pragma once
// src: public/datamap.h (Source data description / prediction tables), client.dll copy of the layout
//      that server.dll's initializers gave (work/src/server.dll/include/w160_datadesc.h), checked against
//      client.dll's own initializers (first ones: client.dll 0x03a2a0 SPAWNGROUP_HEADER, 0x600c80
//      C_BaseModelEntity prediction table). Own header (worker w171).
//
// typedescription_t (stride 0x68, Source 1 member order):
//   +0x00 field type (u8)        +0x08 C++ member name    +0x10 member offset    +0x14 element count (u16)
//   +0x18 flags                  +0x20 external (map/input) name                 +0x28 save/restore ops
//   +0x30 input function (pointer to member of C_BaseEntity)                     +0x38 embedded datamap
//   +0x40 size in bytes (i32)    +0x44 tolerance (f32: prediction tables store per-field tolerances here)
//   +0x48 override field         +0x50 override count (u16)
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
    datamap_t* td;                             // +0x38
    int32_t fieldSizeInBytes;                  // +0x40
    float fieldTolerance;                      // +0x44
    typedescription_t* override_field;         // +0x48
    uint16_t override_count;                   // +0x50
    IPredictionCopyOps* pPredictionCopyOps;    // +0x58 guess: name (type from RTTI)
    void* pReserved60;                         // +0x60 guess: always null in shipped tables
};
static_assert(sizeof(typedescription_t) == 0x68, "typedescription_t size");
static_assert(offsetof(typedescription_t, inputFunc) == 0x30, "typedescription_t::inputFunc");
static_assert(offsetof(typedescription_t, fieldSizeInBytes) == 0x40, "typedescription_t::fieldSizeInBytes");
static_assert(offsetof(typedescription_t, override_count) == 0x50, "typedescription_t::override_count");
static_assert(offsetof(typedescription_t, pPredictionCopyOps) == 0x58, "typedescription_t::pPredictionCopyOps");

struct datamap_t {
    typedescription_t* dataDesc;         // +0x00
    int32_t dataNumFields;               // +0x08
    const char* dataClassName;           // +0x10
    datamap_t* baseMap;                  // +0x18
};
static_assert(sizeof(datamap_t) == 0x20, "datamap_t size");
