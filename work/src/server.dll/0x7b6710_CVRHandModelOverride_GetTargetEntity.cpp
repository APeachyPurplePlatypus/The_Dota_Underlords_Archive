// src: RTTI (.?AVCVRHandModelOverride@@ in server.dll:0x7b6710, 356 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h read-only.
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"

class CVRHandModelOverride;

struct CVRSceneNode {
    uint64_t m_aSceneHeader[0x40 / sizeof(uint64_t)];
    CVRHandModelOverride* m_pOwner; // +0x40
};
static_assert(offsetof(CVRSceneNode, m_pOwner) == 0x40, "m_pOwner");

struct CVRBodyComponent {
    uint64_t m_aBodyHeader[0x48 / sizeof(uint64_t)];
    CVRSceneNode* m_pParentSceneNode; // +0x48
};
static_assert(offsetof(CVRBodyComponent, m_pParentSceneNode) == 0x48, "m_pParentSceneNode");

class CVRHandModelOverride : public CEntityInstance {
public:
    CVRHandModelOverride* GetOverrideTarget(); // server.dll:0x7b6710 (356 B)

    CVRHandModelOverride* CallGetMoveRoot() {
        typedef CVRHandModelOverride* (*Fn)(CVRHandModelOverride*);
        return (*reinterpret_cast<Fn* const*>(this))[0x238 / 8](this);
    }

    CVRHandModelOverride* CallGetVRHandTarget() {
        typedef CVRHandModelOverride* (*Fn)(CVRHandModelOverride*);
        return (*reinterpret_cast<Fn* const*>(this))[0x870 / 8](this);
    }

    CVRHandModelOverride* GetMoveParentEntity() const {
        CVRSceneNode* pParentNode = m_pBodyComponent->m_pParentSceneNode;
        return pParentNode ? pParentNode->m_pOwner : nullptr;
    }

    uint64_t m_aEntityPrefix[(0x1a0 - sizeof(CEntityInstance)) / sizeof(uint64_t)];
    CVRBodyComponent* m_pBodyComponent; // +0x1a0
    uint64_t m_aOverrideFields[(0x7f0 - 0x1a8) / sizeof(uint64_t)];
    CBaseHandle m_hOverrideOwner;       // +0x7f0
};
static_assert(offsetof(CVRHandModelOverride, m_pBodyComponent) == 0x1a0, "m_pBodyComponent");
static_assert(offsetof(CVRHandModelOverride, m_hOverrideOwner) == 0x7f0, "m_hOverrideOwner");

CVRHandModelOverride* CVRHandModelOverride::GetOverrideTarget() {
    CBaseEntity* pOwner = GameEntityFromHandle(m_hOverrideOwner);
    if (pOwner && reinterpret_cast<CVRHandModelOverride*>(pOwner)->CallGetVRHandTarget()) {
        CBaseEntity* pOwnerAgain = GameEntityFromHandle(m_hOverrideOwner);
        if (pOwnerAgain) {
            return reinterpret_cast<CVRHandModelOverride*>(pOwnerAgain)->CallGetVRHandTarget();
        }
        return nullptr;
    }

    CVRHandModelOverride* pParent = GetMoveParentEntity();
    if (!pParent) {
        return this;
    }
    CVRHandModelOverride* pRoot = pParent;
    do {
        pRoot = pParent;
        pParent = pParent->GetMoveParentEntity();
    } while (pParent);
    return pRoot->CallGetMoveRoot();
}
