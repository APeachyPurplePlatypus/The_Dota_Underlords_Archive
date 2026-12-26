// src: RTTI and disasm across server.dll and client.dll (batch 12 tier1/non-pano scalar deleting dtors).
// Canonical recipe: area=tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).
// Targets (4 RVAs / 594 B):
//   server.dll:0xb17990 (151 B, CEntityInstance)
//   client.dll:0xa66820 (151 B, CEntityInstance)
//   server.dll:0xb1d650 (146 B, CUtlVector<uint32_t> scalar deleting dtor)
//   client.dll:0xa4ba10 (146 B, CUtlVector<uint32_t> scalar deleting dtor)

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

// ---- 1-2. server.dll:0xb17990 & client.dll:0xa66820 (151 B each, CEntityInstance) ----
class CEntityIdentity {
public:
    uint8_t m_aHead[0x28]; // +0x00..+0x28 // RULE-EXCEPTION: filler-member, opaque entity identity fields
    void* m_pNameNode;     // +0x28
};

class CEntityNameTable {
public:
    void Remove(void* pEntity, void* pNode); // src: server.dll:0xb3c630 / client.dll:0xa6df20
};
extern CEntityNameTable g_EntityNameTable; // src: server.dll:0x1253aa0 / client.dll:0x111b2d0

class IEntitySystem {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void ReleaseScriptComponent(void* pComp) = 0; // +0x88 (slot 17)
};
extern IEntitySystem* g_pEntitySystem; // src: server.dll:0x125e668 / client.dll:0x1131f98

class IHandleEntity {
public:
    virtual ~IHandleEntity() {}
};

class CEntityInstance : public IHandleEntity {
public:
    uint8_t m_aPad08[0x08];       // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque alignment
    CEntityIdentity* m_pEntity;   // +0x10
    void* m_CScriptComponent;     // +0x18
    uint8_t m_aTail20[0x18];      // +0x20..+0x38 // RULE-EXCEPTION: filler-member, opaque instance fields

    CEntityInstance();
    ~CEntityInstance() override {
        if (m_pEntity && m_pEntity->m_pNameNode) {
            g_EntityNameTable.Remove(this, m_pEntity->m_pNameNode);
            m_pEntity->m_pNameNode = nullptr;
        }
        if (m_CScriptComponent && g_pEntitySystem) {
            g_pEntitySystem->ReleaseScriptComponent(m_CScriptComponent);
        }
        m_CScriptComponent = nullptr;
    }
};
static_assert(offsetof(CEntityInstance, m_pEntity) == 0x10, "m_pEntity");
static_assert(offsetof(CEntityInstance, m_CScriptComponent) == 0x18, "m_CScriptComponent");
static_assert(sizeof(CEntityInstance) == 0x38, "CEntityInstance size");
CEntityInstance::CEntityInstance() {}

// ---- 3-4. server.dll:0xb1d650 & client.dll:0xa4ba10 (146 B each, CUtlVector<uint32_t> SDD) ----
template <typename T>
class CUtlMemoryRaw {
public:
    ~CUtlMemoryRaw() {
        Purge();
    }
    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c
};

template <typename T>
class CUtlVectorRaw {
public:
    ~CUtlVectorRaw() {
        Purge();
    }
    void RemoveAll() {
        for (int i = m_Size; --i >= 0;) {
        }
        m_Size = 0;
    }
    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }
    int m_Size;               // +0x00
    CUtlMemoryRaw<T> m_Memory;// +0x08
};
static_assert(sizeof(CUtlVectorRaw<uint32_t>) == 0x18, "CUtlVectorRaw size");

void DeleteEntityHandleVec(CUtlVectorRaw<uint32_t>* pVec) {
    if (pVec) {
        delete pVec;
    }
}
