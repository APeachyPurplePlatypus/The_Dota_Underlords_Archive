// src: RTTI (.?AVCFuncVPhysicsClip@@ in server.dll:0x7fa2d0, 326 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h read-only.
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"

class CPhysicsObjectClip {
public:
    bool CallIsMoveable() {
        typedef bool (*Fn)(CPhysicsObjectClip*);
        return (*reinterpret_cast<Fn* const*>(this))[0x528 / 8](this);
    }
};

class CPhysicsListClip {
public:
    int32_t CallGetCount() {
        typedef int32_t (*Fn)(CPhysicsListClip*);
        return (*reinterpret_cast<Fn* const*>(this))[0x60 / 8](this);
    }

    CPhysicsObjectClip* CallGetObject(int32_t nIndex) {
        typedef CPhysicsObjectClip* (*Fn)(CPhysicsListClip*, int32_t);
        return (*reinterpret_cast<Fn* const*>(this))[0x70 / 8](this, nIndex);
    }
};

struct CPhysicsBodyClip {
    uint64_t m_aBodyFields[0x250 / sizeof(uint64_t)];
    CPhysicsListClip* m_pPhysicsList; // +0x250
};
static_assert(offsetof(CPhysicsBodyClip, m_pPhysicsList) == 0x250, "m_pPhysicsList");

class CCollisionOwnerClip {
public:
    CPhysicsBodyClip* CallGetPhysicsBody() {
        typedef CPhysicsBodyClip* (*Fn)(CCollisionOwnerClip*);
        return (*reinterpret_cast<Fn* const*>(this))[0x48 / 8](this);
    }
};

struct CCollisionPropertyClip {
    uint64_t m_pVTable;
    CCollisionOwnerClip* m_pOwner; // +0x08
};
static_assert(offsetof(CCollisionPropertyClip, m_pOwner) == 0x08, "m_pOwner");

class CClipCandidateEntity : public CEntityInstance {
public:
    CPhysicsObjectClip* VPhysicsGetObject() const {
        if (!m_pCollision) {
            return nullptr;
        }
        CPhysicsBodyClip* pBody = m_pCollision->m_pOwner->CallGetPhysicsBody();
        if (!pBody) {
            return nullptr;
        }
        CPhysicsListClip* pList = pBody->m_pPhysicsList;
        if (!pList || pList->CallGetCount() <= 0) {
            return nullptr;
        }
        return pList->CallGetObject(0);
    }

    CCollisionPropertyClip* m_pCollision; // +0x38
    uint8_t m_aEntityState[0x20d - 0x40];
    uint8_t m_MoveType;                   // +0x20d
};
static_assert(offsetof(CClipCandidateEntity, m_pCollision) == 0x38, "m_pCollision");
static_assert(offsetof(CClipCandidateEntity, m_MoveType) == 0x20d, "m_MoveType");

class CBaseFilterClip : public CBaseEntity {
public:
    bool CallPassesFilterImpl(CBaseEntity* pCaller, CBaseEntity* pEntity) {
        typedef bool (*Fn)(CBaseFilterClip*, CBaseEntity*, CBaseEntity*);
        return (*reinterpret_cast<Fn* const*>(this))[0x690 / 8](this, pCaller, pEntity);
    }

    bool m_bNegated; // +0x440
};
static_assert(offsetof(CBaseFilterClip, m_bNegated) == 0x440, "m_bNegated");

class CFuncVPhysicsClip : public CBaseEntity {
public:
    bool ShouldBlockEntity(CClipCandidateEntity* pOther); // server.dll:0x7fa2d0 (326 B)

    uint64_t m_aClipFields[(0x640 - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    CBaseHandle m_hFilter; // +0x640
};
static_assert(offsetof(CFuncVPhysicsClip, m_hFilter) == 0x640, "m_hFilter");

bool CFuncVPhysicsClip::ShouldBlockEntity(CClipCandidateEntity* pOther) {
    CBaseFilterClip* pFilter = static_cast<CBaseFilterClip*>(EntityFromHandle(m_hFilter));
    if (pFilter) {
        bool bPass = pFilter->CallPassesFilterImpl(this, reinterpret_cast<CBaseEntity*>(pOther));
        return pFilter->m_bNegated ? !bPass : bPass;
    }
    if (pOther->VPhysicsGetObject() && pOther->m_MoveType == 6 && pOther->VPhysicsGetObject()->CallIsMoveable()) {
        return true;
    }
    return false;
}
