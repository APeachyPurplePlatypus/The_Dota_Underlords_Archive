// src: RTTI (.?AVCBasePlayer@@ in server.dll:0x8e80a0, 330 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h read-only.
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"

class CPhysicsObjectTouch {
public:
    bool CallIsMoveable() {
        typedef bool (*Fn)(CPhysicsObjectTouch*);
        return (*reinterpret_cast<Fn* const*>(this))[0x528 / 8](this);
    }
};

class CPhysicsListTouch {
public:
    int32_t CallGetCount() {
        typedef int32_t (*Fn)(CPhysicsListTouch*);
        return (*reinterpret_cast<Fn* const*>(this))[0x60 / 8](this);
    }

    CPhysicsObjectTouch* CallGetObject(int32_t nIndex) {
        typedef CPhysicsObjectTouch* (*Fn)(CPhysicsListTouch*, int32_t);
        return (*reinterpret_cast<Fn* const*>(this))[0x70 / 8](this, nIndex);
    }
};

struct CPhysicsBodyTouch {
    uint64_t m_aBodyFields[0x250 / sizeof(uint64_t)];
    CPhysicsListTouch* m_pPhysicsList; // +0x250
};
static_assert(offsetof(CPhysicsBodyTouch, m_pPhysicsList) == 0x250, "m_pPhysicsList");

class CCollisionOwnerTouch {
public:
    CPhysicsBodyTouch* CallGetPhysicsBody() {
        typedef CPhysicsBodyTouch* (*Fn)(CCollisionOwnerTouch*);
        return (*reinterpret_cast<Fn* const*>(this))[0x48 / 8](this);
    }
};

struct CCollisionPropertyTouch {
    uint64_t m_pVTable;
    CCollisionOwnerTouch* m_pOwner; // +0x08
    uint8_t m_aBoundsFields[0x53 - 0x10];
    uint8_t m_nSolidType;           // +0x53
    uint8_t m_nSolidFlagsLow;       // +0x54
    uint8_t m_nSolidFlagsHigh;      // +0x55
    uint8_t m_nCollisionGroup;      // +0x56
};
static_assert(offsetof(CCollisionPropertyTouch, m_nSolidType) == 0x53, "m_nSolidType");
static_assert(offsetof(CCollisionPropertyTouch, m_nCollisionGroup) == 0x56, "m_nCollisionGroup");

class CTouchCandidateEntity : public CEntityInstance {
public:
    CCollisionPropertyTouch* CallGetCollisionProp() {
        typedef CCollisionPropertyTouch* (*Fn)(CTouchCandidateEntity*);
        return (*reinterpret_cast<Fn* const*>(this))[0xd8 / 8](this);
    }

    CPhysicsObjectTouch* VPhysicsGetObject() const {
        if (!m_pCollision) {
            return nullptr;
        }
        CPhysicsBodyTouch* pBody = m_pCollision->m_pOwner->CallGetPhysicsBody();
        if (!pBody) {
            return nullptr;
        }
        CPhysicsListTouch* pList = pBody->m_pPhysicsList;
        if (!pList || pList->CallGetCount() <= 0) {
            return nullptr;
        }
        return pList->CallGetObject(0);
    }

    CCollisionPropertyTouch* m_pCollision; // +0x38
    uint8_t m_aEntityPrefix[0x20d - 0x40];
    uint8_t m_MoveType;                    // +0x20d
};
static_assert(offsetof(CTouchCandidateEntity, m_pCollision) == 0x38, "m_pCollision");
static_assert(offsetof(CTouchCandidateEntity, m_MoveType) == 0x20d, "m_MoveType");

class CServerPlayerPhysicsTouch : public CEntityInstance {
public:
    void CheckTouchedPhysicsObject(CTouchCandidateEntity* pOther); // server.dll:0x8e80a0 (330 B)

    uint64_t m_aEntityHeader[(0x324 - sizeof(CEntityInstance)) / sizeof(uint64_t)];
    uint32_t m_nGroundAlign;
    CBaseHandle m_hGroundEntity;        // +0x324
    uint64_t m_aPlayerBody[(0xec8 - 0x328) / sizeof(uint64_t)];
    bool m_bTouchedPhysicsObject;       // +0xec8
};
static_assert(offsetof(CServerPlayerPhysicsTouch, m_hGroundEntity) == 0x324, "m_hGroundEntity");
static_assert(offsetof(CServerPlayerPhysicsTouch, m_bTouchedPhysicsObject) == 0xec8, "m_bTouchedPhysicsObject");

void CServerPlayerPhysicsTouch::CheckTouchedPhysicsObject(CTouchCandidateEntity* pOther) {
    if (reinterpret_cast<CBaseEntity*>(pOther) == GameEntityFromHandle(m_hGroundEntity)) {
        return;
    }
    if (pOther->m_MoveType != 6) {
        return;
    }
    if (!pOther->CallGetCollisionProp() || pOther->CallGetCollisionProp()->m_nSolidType != 6) {
        return;
    }
    if (pOther->CallGetCollisionProp()) {
        uint8_t nGroup = pOther->CallGetCollisionProp()->m_nCollisionGroup;
        if (nGroup == 2 || nGroup == 14) {
            return;
        }
    }
    CPhysicsObjectTouch* pPhys = pOther->VPhysicsGetObject();
    if (pPhys && pPhys->CallIsMoveable()) {
        m_bTouchedPhysicsObject = true;
    }
}
