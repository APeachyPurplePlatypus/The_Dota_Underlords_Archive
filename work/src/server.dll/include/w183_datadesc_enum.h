#pragma once
// Variant (worker w183) for tables whose +0x38 slot holds enum type names: identical to w183_datadesc.h
// except that +0x38 is declared untyped. In the shipped tables this slot holds the embedded datamap_t of
// FIELD_EMBEDDED entries AND, for entries flagged 0x100000 on enum members, the enum's type name string
// (w170's finding, include/w170_datadesc.h on the server). One aggregate initializer must accept both kinds of
// pointer. guess: the real Source 2 declaration (a union or a void pointer) and member name are unknown.
// Only tables that carry an enum type name use this header (the code of the other tables is the same with
// either declaration; checked on 21 server tables).
// src: public/datamap.h (Source data description tables) re-derived from server.dll's shipped
//      data-description initializers. Own header (worker w183): the layout and initializer model of
//      include/w160_datadesc.h (read that header and work/notes/datadesc-family-w160.md for the evidence)
//      with the members at +0x48 and +0x50 corrected:
//   +0x48 int flatOffset[TD_OFFSET_COUNT] (two 32-bit members) and +0x50 unsigned short flatGroup, the
//   Source 1 (Alien Swarm / CS:GO) spelling, instead of a pointer and a 16-bit count. Evidence: client.dll's
//   CBaseCombatWeapon prediction table 0x7ae070 stores qword [+0x44] (tolerance + flatOffset[0]),
//   dword [+0x4c] and word [+0x50] (w171's finding), and the 29 tables parked as "constant 1 in rcx vs rdx"
//   (globalentity_t 0x0639e0, HandHistoryInfo_t 0x07e660, hudtextparms_t 0x3a3ba0, ...) get the shipped
//   register allocation only with the int array (same store set, the zero stores at +0x48 come from two
//   32-bit members instead of one pointer). Every table matched with the old layout matches with this one.
// datamap_t: +0x00 dataDesc, +0x08 dataNumFields, +0x10 dataClassName, +0x18 baseMap.
//
// Initializer model (w160/w169/w170): a function-local static array whose element 0 is the empty
// FIELD_VOID entry, `dataNumFields = ARRAYSIZE - 1` and `dataDesc = &dataDesc[1]` after the guard; the
// static data holds everything up to the first initializer that is not a constant expression, the rest
// is stored at run time under the thread-safe-static guard. DataDescFlags / DataDescFieldSize mark those
// non-constant steps (spelling unknown).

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

// Source 1 datamap.h: offsets of a field in the normal and the packed (flattened) layout.
enum {
    TD_OFFSET_NORMAL = 0,
    TD_OFFSET_PACKED = 1,
    TD_OFFSET_COUNT,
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
    const void* td;                      // +0x38 embedded datamap_t*, or an enum type name (see above)
    int32_t fieldSizeInBytes;            // +0x40
    float fieldTolerance;                // +0x44
    int32_t flatOffset[TD_OFFSET_COUNT]; // +0x48
    uint16_t flatGroup;                  // +0x50
    void* pReserved58;                   // +0x58 guess: always null in server tables
    void* pReserved60;                   // +0x60 guess: always null in shipped tables
};
static_assert(sizeof(typedescription_t) == 0x68, "typedescription_t size");
static_assert(offsetof(typedescription_t, inputFunc) == 0x30, "typedescription_t::inputFunc");
static_assert(offsetof(typedescription_t, fieldSizeInBytes) == 0x40, "typedescription_t::fieldSizeInBytes");
static_assert(offsetof(typedescription_t, flatOffset) == 0x48, "typedescription_t::flatOffset");
static_assert(offsetof(typedescription_t, flatGroup) == 0x50, "typedescription_t::flatGroup");

struct datamap_t {
    typedescription_t* dataDesc;         // +0x00
    int32_t dataNumFields;               // +0x08
    const char* dataClassName;           // +0x10
    datamap_t* baseMap;                  // +0x18
};
static_assert(sizeof(datamap_t) == 0x20, "datamap_t size");
