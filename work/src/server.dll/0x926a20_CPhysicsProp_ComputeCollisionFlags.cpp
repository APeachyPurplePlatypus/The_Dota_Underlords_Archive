// src: RTTI (CPhysicsProp, server.dll:0x926a20)
#include <stddef.h>
#include <stdint.h>

class CPropParentEntity {
public:
    void** m_pVTable;

    uint32_t GetPropFlags() {
        typedef uint32_t (*FnV90)(CPropParentEntity*);
        return reinterpret_cast<FnV90>(m_pVTable[0x90 / 8])(this);
    }

    bool IsPlayer() {
        typedef bool (*FnV498)(CPropParentEntity*);
        return reinterpret_cast<FnV498>(m_pVTable[0x498 / 8])(this);
    }
};

struct CPropBodyNode {
    uint8_t m_aBodyFields[0x40];
    CPropParentEntity* m_pParent; // +0x40
};

struct CPropHierarchy {
    uint8_t m_aHierarchyFields[0x48];
    CPropBodyNode* m_pBody; // +0x48
};

class CPhysicsProp {
public:
    uint8_t m_aEntityPrefix[0x1a0];
    CPropHierarchy* m_pHierarchy; // +0x1a0
    uint8_t m_aMidFields[0xac];   // +0x1a8..+0x254
    uint32_t m_spawnflags;        // +0x254

    static uint32_t QueryParentFlags(CPropBodyNode* pBody) {
        if (pBody && pBody->m_pParent) {
            CPropParentEntity* pParent = pBody->m_pParent;
            uint32_t nFlags = pParent->GetPropFlags() & 0x8fu;
            if (pParent->IsPlayer()) {
                nFlags |= 0x80u;
            }
            return nFlags;
        }
        return 0x80u;
    }

    uint32_t ComputeCollisionFlags();
};
static_assert(offsetof(CPhysicsProp, m_pHierarchy) == 0x1a0, "m_pHierarchy");
static_assert(offsetof(CPhysicsProp, m_spawnflags) == 0x254, "m_spawnflags");

uint32_t CPhysicsProp::ComputeCollisionFlags() {
    uint32_t nFlags = QueryParentFlags(m_pHierarchy->m_pBody);

    uint32_t sf = m_spawnflags;
    nFlags |= 0x40000000u;
    if ((bool)((sf >> 8) & 1u)) {
        nFlags |= 1u;
    }
    if ((bool)((sf >> 0xe) & 1u)) {
        nFlags |= 0x20u;
    }
    if ((bool)((sf >> 0x18) & 1u)) {
        nFlags |= 0x800u;
    }
    if ((bool)((sf >> 0x17) & 1u)) {
        nFlags |= 0x1000u;
    }
    return nFlags;
}
