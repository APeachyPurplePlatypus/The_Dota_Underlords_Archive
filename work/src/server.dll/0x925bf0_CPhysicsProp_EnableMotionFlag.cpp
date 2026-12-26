// src: server.dll:0x925bf0 (175 B), physics object game-flag 0x80 & spawnflag bit 9 clearer.
//      Uses frozen source2/networkvar.h read-only.
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/networkvar.h"

class CPhysicsObjFlagClear {
public:
    uint32_t CallGetGameFlags() {
        typedef uint32_t (*Fn)(CPhysicsObjFlagClear*);
        return (*reinterpret_cast<Fn* const*>(this))[0x440 / 8](this);
    }

    void CallSetGameFlags(uint32_t nFlags) {
        typedef void (*Fn)(CPhysicsObjFlagClear*, uint32_t);
        (*reinterpret_cast<Fn* const*>(this))[0x448 / 8](this, nFlags);
    }
};

class CPhysicsListFlagClear {
public:
    int32_t CallGetCount() {
        typedef int32_t (*Fn)(CPhysicsListFlagClear*);
        return (*reinterpret_cast<Fn* const*>(this))[0x60 / 8](this);
    }

    CPhysicsObjFlagClear* CallGetObject(int32_t nIndex) {
        typedef CPhysicsObjFlagClear* (*Fn)(CPhysicsListFlagClear*, int32_t);
        return (*reinterpret_cast<Fn* const*>(this))[0x70 / 8](this, nIndex);
    }
};

struct CPhysicsBodyFlagClear {
    uint64_t m_aBodyFields[0x250 / sizeof(uint64_t)];
    CPhysicsListFlagClear* m_pPhysicsList; // +0x250
};
static_assert(offsetof(CPhysicsBodyFlagClear, m_pPhysicsList) == 0x250, "m_pPhysicsList");

class CCollisionOwnerFlagClear {
public:
    CPhysicsBodyFlagClear* CallGetPhysicsBody() {
        typedef CPhysicsBodyFlagClear* (*Fn)(CCollisionOwnerFlagClear*);
        return (*reinterpret_cast<Fn* const*>(this))[0x48 / 8](this);
    }
};

struct CCollisionPropertyFlagClear {
    uint64_t m_pVTable;
    CCollisionOwnerFlagClear* m_pOwner; // +0x08
};
static_assert(offsetof(CCollisionPropertyFlagClear, m_pOwner) == 0x08, "m_pOwner");

class CServerPhysicsFlagClearer : public CEntityInstance {
public:
    typedef CServerPhysicsFlagClearer ThisClass;

    void ClearNoPlayerCollision(); // server.dll:0x925bf0 (175 B)

    void NetworkStateChanged(uint32_t nFieldOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex) {
        typedef void (*Fn)(CServerPhysicsFlagClearer*, uint32_t, int32_t, ChangeAccessorFieldPathIndex_t);
        (*reinterpret_cast<Fn* const*>(this))[0xa0 / 8](this, nFieldOffset, nArrayIndex, nPathIndex);
    }

    CPhysicsObjFlagClear* VPhysicsGetObject() const {
        if (!m_pCollision) {
            return nullptr;
        }
        CPhysicsBodyFlagClear* pBody = m_pCollision->m_pOwner->CallGetPhysicsBody();
        if (!pBody) {
            return nullptr;
        }
        CPhysicsListFlagClear* pList = pBody->m_pPhysicsList;
        if (!pList || pList->CallGetCount() <= 0) {
            return nullptr;
        }
        return pList->CallGetObject(0);
    }

    CCollisionPropertyFlagClear* m_pCollision; // +0x38
    uint64_t m_aEntityPrefix[(0x250 - 0x40) / sizeof(uint64_t)];
    uint32_t m_nSpawnAlign;
    CNetworkVar(uint32_t, m_nSpawnFlags);      // +0x254
};
static_assert(offsetof(CServerPhysicsFlagClearer, m_pCollision) == 0x38, "m_pCollision");
static_assert(offsetof(CServerPhysicsFlagClearer, m_nSpawnFlags) == 0x254, "m_nSpawnFlags");

void CServerPhysicsFlagClearer::ClearNoPlayerCollision() {
    CPhysicsObjFlagClear* pPhys = VPhysicsGetObject();
    if (pPhys) {
        pPhys->CallSetGameFlags(static_cast<uint16_t>(pPhys->CallGetGameFlags() & ~0x80u));
    }
    m_nSpawnFlags = m_nSpawnFlags & ~(1u << 9);
}
