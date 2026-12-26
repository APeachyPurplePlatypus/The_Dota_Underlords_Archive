#pragma once
// src: public/datamap.h (Source data description tables) re-derived from server.dll's shipped
//      data-description initializers. Own header (worker w170): same layout and initializer model as
//      include/w160_datadesc.h (read that header for the evidence), with one difference:
//
//   +0x38 is declared untyped here. In the shipped tables this slot holds the embedded datamap_t of
//   FIELD_EMBEDDED entries (e.g. CSkyCamera::m_skyboxData) AND, for entries flagged 0x100000 on enum
//   members (field type 57 = one-byte integer), the enum's type name string (e.g. "SolidType_t" in
//   CCollisionProperty, "MoveType_t" in lerpdata_t). One aggregate initializer must accept both kinds
//   of pointer, which a C++14 aggregate can only do through a member type both convert to.
//   guess: the real Source 2 declaration (a union or a void pointer) and member name are unknown.
//   Only tables that carry an enum type name use this header; the others use w160_datadesc.h.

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

// guess: the real spelling of the non-constant steps is unknown (see w160_datadesc.h).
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
    const void* td;                      // +0x38 embedded datamap_t*, or enum type name (see above)
    int32_t fieldSizeInBytes;            // +0x40
    float fieldTolerance;                // +0x44
    typedescription_t* override_field;   // +0x48
    uint16_t override_count;             // +0x50
    void* pReserved58;                   // +0x58 guess: always null in shipped tables
    void* pReserved60;                   // +0x60 guess: always null in shipped tables
};
static_assert(sizeof(typedescription_t) == 0x68, "typedescription_t size");
static_assert(offsetof(typedescription_t, inputFunc) == 0x30, "typedescription_t::inputFunc");
static_assert(offsetof(typedescription_t, td) == 0x38, "typedescription_t::td");
static_assert(offsetof(typedescription_t, fieldSizeInBytes) == 0x40, "typedescription_t::fieldSizeInBytes");
static_assert(offsetof(typedescription_t, override_count) == 0x50, "typedescription_t::override_count");

struct datamap_t {
    typedescription_t* dataDesc;         // +0x00
    int32_t dataNumFields;               // +0x08
    const char* dataClassName;           // +0x10
    datamap_t* baseMap;                  // +0x18
};
static_assert(sizeof(datamap_t) == 0x20, "datamap_t size");
