#pragma once
// Element types of out-of-line CUtlVector<T>::InsertMultipleBefore instantiations whose vector type is named by the RTTI
// of a schema collection manipulator (CSchemaUtlVectorManipulator<CUtlVector<T, CUtlMemory<T, int>>, T>), declared here
// because no shared header had them. Layout: schema (work/schemas/client.dll.json / server.dll.json: size, alignment and
// the schema-visible fields) + the public Source SDK 2013 member lists for the fields the schema does not describe.
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "mathlib_types.h"

class IPhysicsObject;
class IPhysicsConstraint;

// src: RTTI .?AV?$CUtlVector@Vmatrix3x4a_t@@V?$CUtlMemory@Vmatrix3x4a_t@@H@@@@ (client.dll:0x614040);
//      public SDK mathlib/mathlib.h: the 16-byte aligned matrix3x4_t.
class __declspec(align(16)) matrix3x4a_t : public matrix3x4_t {
public:
    // src: public Source SDK mathlib/mathlib.h; server.dll:0x98c322 (unaligned read, aligned write)
    matrix3x4a_t& operator=(const matrix3x4_t& src) {
        memcpy(this, &src, sizeof(matrix3x4_t));
        return *this;
    }
};
static_assert(sizeof(matrix3x4a_t) == 48, "matrix3x4a_t");

// src: schema ragdollelement_t (40 B, align 8: originParentSpace +0, parentIndex +32, m_flRadius +36);
//      public SDK ragdoll_shared.h for the two object pointers between them.
struct ragdollelement_t {
    Vector originParentSpace;         // +0x00 schema
    IPhysicsObject* pObject;          // +0x10 (public SDK name; not a schema field)
    IPhysicsConstraint* pConstraint;  // +0x18 (public SDK name; not a schema field)
    int parentIndex;                  // +0x20 schema
    float m_flRadius;                 // +0x24 schema
};
static_assert(sizeof(ragdollelement_t) == 40 && offsetof(ragdollelement_t, parentIndex) == 32, "ragdollelement_t");

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;

// src: schema TierChancePerHeroRank (20 B, align 4, one field flHeroTierChance spanning the struct = float[5]).
struct TierChancePerHeroRank {
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // inlined in server.dll:0xc3f00 guess: name
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // inlined in server.dll:0xbffc0 guess: name

    float flHeroTierChance[5];
};
static_assert(sizeof(TierChancePerHeroRank) == 20, "TierChancePerHeroRank");
