// src: guess - CEntityInstance component/property lookup with cached readiness flag (client.dll:0x5e6a50, 283 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

extern int32_t g_nComponentSlotIndex; // src: client.dll:0x10a9940

struct CComponentHandleData {
    void* m_pResource; // +0x00
};

// src: guess - component target returned by virtual slot 9 (+0x48)
class IComponentTarget {
public:
    uint8_t m_targetFields[0x210];
    CComponentHandleData* m_pHandleData; // +0x210
};
static_assert(offsetof(IComponentTarget, m_pHandleData) == 0x210, "m_pHandleData");

// src: guess - component host interface at entry+0x08 (GetTarget at slot 9, +0x48)
class IComponentHost {
public:
    virtual void QueryA() = 0;
    virtual void QueryB() = 0;
    virtual void QueryC() = 0;
    virtual void QueryD() = 0;
    virtual void QueryE() = 0;
    virtual void QueryF() = 0;
    virtual void QueryG() = 0;
    virtual void QueryH() = 0;
    virtual void QueryI() = 0;
    virtual IComponentTarget* GetTarget() = 0; // +0x48
};

struct CEntityEntry {
    void* m_pEntryBase;
    IComponentHost* m_pHost; // +0x08
};

struct CEntityComponentMeta {
    uint8_t m_metaFields[0x58];
    const uint16_t* m_pSlotTable; // +0x58
};
static_assert(offsetof(CEntityComponentMeta, m_pSlotTable) == 0x58, "m_pSlotTable");

struct CEntityComponentMap {
    CEntityEntry** m_ppEntries;    // +0x00
    CEntityComponentMeta* m_pMeta; // +0x08

    CEntityEntry* LookupEntry() const {
        if (m_ppEntries) {
            uint16_t nSlot = m_pMeta->m_pSlotTable[g_nComponentSlotIndex];
            if (nSlot != 0xffffu) {
                return *reinterpret_cast<CEntityEntry**>(reinterpret_cast<uint8_t*>(m_ppEntries) + nSlot);
            }
        }
        return nullptr;
    }
};

// src: guess - entity subset matching client.dll:0x5e6a50 (283 B)
class CEntityWithComponent {
public:
    uint8_t m_baseFields[0x10];
    CEntityComponentMap* m_pComponentMap; // +0x10
    uint8_t m_entityBody[0x728 - 0x18];
    bool m_bHasTargetResource;            // +0x728

    IComponentTarget* ResolveTarget() const {
        return m_pComponentMap->LookupEntry()->m_pHost->GetTarget();
    }

    // src: guess - caches presence of target handle data and returns its resource pointer
    void* GetTargetResource();
};
static_assert(offsetof(CEntityWithComponent, m_pComponentMap) == 0x10, "m_pComponentMap");
static_assert(offsetof(CEntityWithComponent, m_bHasTargetResource) == 0x728, "m_bHasTargetResource");

static inline CComponentHandleData* GetHandleData(const CEntityWithComponent* pEntity) {
    IComponentTarget* pTarget = pEntity->ResolveTarget();
    return pTarget ? pTarget->m_pHandleData : nullptr;
}

void* CEntityWithComponent::GetTargetResource() {
    if (!m_bHasTargetResource && GetHandleData(this)) {
        if (!m_bHasTargetResource && GetHandleData(this)) {
            m_bHasTargetResource = true;
        }
    }
    CComponentHandleData* pData = GetHandleData(this);
    return pData ? pData->m_pResource : nullptr;
}
