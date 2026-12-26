// src: RTTI (.?AVCPhysConstraint@@ in server.dll:0x8a4760, 290 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h read-only.
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"

class CPhysConstraintActivate;

class IPhysConstraintNotify {
public:
    void CallRegisterDependent(CPhysConstraintActivate* pConstraint, CBaseEntity* pEntity) {
        typedef void (*Fn)(IPhysConstraintNotify*, CPhysConstraintActivate*, CBaseEntity*);
        (*reinterpret_cast<Fn* const*>(this))[0x00 / 8](this, pConstraint, pEntity);
    }
};

extern IPhysConstraintNotify* g_pPhysConstraintNotify;

class IPhysicsConstraintObj {
public:
    void CallActivate() {
        typedef void (*Fn)(IPhysicsConstraintObj*);
        (*reinterpret_cast<Fn* const*>(this))[0x108 / 8](this);
    }

    void CallDeactivate() {
        typedef void (*Fn)(IPhysicsConstraintObj*);
        (*reinterpret_cast<Fn* const*>(this))[0x110 / 8](this);
    }
};

class CConstraintAttachedBody {
public:
    uint32_t CallGetEntityHandleIndex() {
        typedef uint32_t (*Fn)(CConstraintAttachedBody*);
        return (*reinterpret_cast<Fn* const*>(this))[0x460 / 8](this);
    }
};

struct CConstraintAttachPair {
    void* m_pWorldContext;
    void* m_pConstraintGroup;
    void* m_pOwnerSystem;
    CConstraintAttachedBody* m_pBodyA; // +0x18
    CConstraintAttachedBody* m_pBodyB; // +0x20
};
static_assert(offsetof(CConstraintAttachPair, m_pBodyA) == 0x18, "m_pBodyA");
static_assert(offsetof(CConstraintAttachPair, m_pBodyB) == 0x20, "m_pBodyB");

class CPhysConstraintActivate : public CEntityInstance {
public:
    void ActivateConstraint(const CConstraintAttachPair* pPair); // server.dll:0x8a4760 (290 B)

    uint64_t m_aEntityPrefix[(0x250 - sizeof(CEntityInstance)) / sizeof(uint64_t)];
    uint32_t m_nSpawnAlign;
    uint32_t m_nConstraintFlags;         // +0x254
    uint64_t m_aEntityBody[(0x440 - 0x258) / sizeof(uint64_t)];
    IPhysicsConstraintObj* m_pConstraint; // +0x440
};
static_assert(offsetof(CPhysConstraintActivate, m_nConstraintFlags) == 0x254, "m_nConstraintFlags");
static_assert(offsetof(CPhysConstraintActivate, m_pConstraint) == 0x440, "m_pConstraint");

void CPhysConstraintActivate::ActivateConstraint(const CConstraintAttachPair* pPair) {
    if (pPair->m_pBodyA && pPair->m_pBodyB) {
        CBaseEntity* pEntityA = EntityFromHandle(CBaseHandle(pPair->m_pBodyA->CallGetEntityHandleIndex()));
        if (pEntityA) {
            g_pPhysConstraintNotify->CallRegisterDependent(this, pEntityA);
        }
        CBaseEntity* pEntityB = EntityFromHandle(CBaseHandle(pPair->m_pBodyB->CallGetEntityHandleIndex()));
        if (pEntityB) {
            g_pPhysConstraintNotify->CallRegisterDependent(this, pEntityB);
        }
    }
    if (m_pConstraint) {
        if (m_nConstraintFlags & 1u) {
            m_pConstraint->CallDeactivate();
        } else {
            m_pConstraint->CallActivate();
        }
    }
}
