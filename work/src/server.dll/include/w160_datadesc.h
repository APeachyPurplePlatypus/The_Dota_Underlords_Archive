#pragma once
// src: public/datamap.h (Source data description tables) re-derived from server.dll's shipped
//      data-description initializers (first one: server.dll 0x002390, CInfoDynamicShadowHintBox).
// Own header (worker w160): the shared headers only forward-declare typedescription_t.
//
// Evidence used for the layout (stride 0x68, verified against the static data in .data; the member
// order is the Source 1 typedescription_t order):
//   +0x00 field type (u8: 1 float, 2 string, 3 vector, 5 integer, as the members' C++ types show)
//   +0x08 C++ member name       +0x10 member offset       +0x14 element count (u16)
//   +0x18 flags (keyfields 6 = SAVE|KEY, inputs 8 = INPUT)  +0x20 external (map/input) name  +0x28 save/restore ops
//   +0x30 input function (pointer to member of CBaseEntity)                     +0x38 embedded datamap
//   +0x40 size in bytes (i32)   +0x44 tolerance (f32)     +0x48 override field  +0x50 override count (u16)
//   +0x58, +0x60 two pointer-sized members that every shipped table leaves null (names unknown).
// datamap_t: +0x00 dataDesc, +0x08 dataNumFields, +0x10 dataClassName, +0x18 baseMap.
//
// The initializers follow the Source BEGIN_DATADESC / END_DATADESC shape: a function-local static
// array whose element 0 is the empty FIELD_VOID entry, `dataNumFields = ARRAYSIZE - 1` and
// `dataDesc = &dataDesc[1]` after the guard. In every shipped table the static data holds element 0
// and the first four members of element 1 while everything from element 1's field type on is stored
// at run time under the thread-safe-static guard. The first member stored at run time is the first
// initializer that is not a constant expression. Across the shipped tables (60 checked) that is the
// flags of an entry flagged SAVE|KEY, else the size in bytes of an entry flagged SAVE or KEY (not
// INPUT); entries with neither flag and input entries are constant. DataDescFlags / DataDescFieldSize
// model those two steps.

#include <stddef.h>
#include <stdint.h>

class CBaseEntity;
struct inputdata_t;
class ISaveRestoreOps;
struct datamap_t;

class CEntityInstance {
public:
    virtual ~CEntityInstance();
};

class CBaseEntity : public CEntityInstance {
public:
    static datamap_t m_DataMap;
};

typedef void (CBaseEntity::*inputfunc_t)(inputdata_t& data);

enum fieldtype_t : uint8_t {
    FIELD_VOID = 0,
};

// guess: the real spelling of the non-constant steps is unknown (see above).
inline int32_t DataDescFlags(int32_t nFlags) {
    return nFlags;
}
inline int32_t DataDescFieldSize(int32_t nBytes) {
    return nBytes;
}

struct typedescription_t {
    fieldtype_t fieldType;               // +0x00
    const char* fieldName;               // +0x08
    int32_t fieldOffset;                 // +0x10
    uint16_t fieldSize;                  // +0x14
    int32_t flags;                       // +0x18
    const char* externalName;            // +0x20
    ISaveRestoreOps* pSaveRestoreOps;    // +0x28
    inputfunc_t inputFunc;               // +0x30
    datamap_t* td;                       // +0x38
    int32_t fieldSizeInBytes;            // +0x40
    float fieldTolerance;                // +0x44
    typedescription_t* override_field;   // +0x48
    uint16_t override_count;             // +0x50
    void* pReserved58;                   // +0x58 guess: always null in shipped tables
    void* pReserved60;                   // +0x60 guess: always null in shipped tables
};
static_assert(sizeof(typedescription_t) == 0x68, "typedescription_t size");
static_assert(offsetof(typedescription_t, inputFunc) == 0x30, "typedescription_t::inputFunc");
static_assert(offsetof(typedescription_t, fieldSizeInBytes) == 0x40, "typedescription_t::fieldSizeInBytes");
static_assert(offsetof(typedescription_t, override_count) == 0x50, "typedescription_t::override_count");

struct datamap_t {
    typedescription_t* dataDesc;         // +0x00
    int32_t dataNumFields;               // +0x08
    const char* dataClassName;           // +0x10
    datamap_t* baseMap;                  // +0x18
};
static_assert(sizeof(datamap_t) == 0x20, "datamap_t size");
