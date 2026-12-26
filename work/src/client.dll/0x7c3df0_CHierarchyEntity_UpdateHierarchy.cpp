// src: client.dll:0x7c3df0 (78 B); callee 0x7c3ab0; caller 0x7cb230 (C_DOTA_LightInfo).
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

class CHierarchyEntity;

struct CHierarchyNode {
    uint8_t m_aPrefix[0x40];      // +0x00..+0x3f // RULE-EXCEPTION: filler-member, opaque node prefix
    CHierarchyEntity* m_pOwner;   // +0x40
    void* m_pReserved;            // +0x48 // RULE-EXCEPTION: filler-member, opaque link field
    CHierarchyNode* m_pFirstChild;  // +0x50
    CHierarchyNode* m_pNextSibling; // +0x58
};
static_assert(offsetof(CHierarchyNode, m_pOwner) == 0x40, "m_pOwner");
static_assert(offsetof(CHierarchyNode, m_pFirstChild) == 0x50, "m_pFirstChild");
static_assert(offsetof(CHierarchyNode, m_pNextSibling) == 0x58, "m_pNextSibling");

class CHierarchyEntity {
public:
    void UpdateSelf();            // client.dll:0x7c3ab0
    void UpdateHierarchy();       // client.dll:0x7c3df0

    CHierarchyEntity* GetFirstChild() const {
        return m_pHierarchy->m_pFirstChild ? m_pHierarchy->m_pFirstChild->m_pOwner : nullptr;
    }
    CHierarchyEntity* GetNextSibling() const {
        return m_pHierarchy->m_pNextSibling ? m_pHierarchy->m_pNextSibling->m_pOwner : nullptr;
    }

    uint8_t m_aPrefix[0x288];     // +0x000..+0x287 // RULE-EXCEPTION: filler-member, opaque entity prefix
    CHierarchyNode* m_pHierarchy; // +0x288
};
static_assert(offsetof(CHierarchyEntity, m_pHierarchy) == 0x288, "m_pHierarchy");

// src: guess - recursively update entity hierarchy across first child and siblings (client.dll:0x7c3df0)
void CHierarchyEntity::UpdateHierarchy() {
    UpdateSelf();
    for (CHierarchyEntity* pChild = GetFirstChild(); pChild != nullptr; pChild = pChild->GetNextSibling()) {
        pChild->UpdateHierarchy();
    }
}
