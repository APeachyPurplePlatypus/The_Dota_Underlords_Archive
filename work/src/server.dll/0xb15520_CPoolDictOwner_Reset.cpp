// src: guess - release pool list and optional secondary sub-object (server.dll:0xb15520, 138 B, 2-DLL twin)
#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Slot00() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Slot02() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void* Slot04() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct FreePoolNode_t {
    FreePoolNode_t* m_pNext;
};

struct FreePoolList_t {
    uint64_t m_Reserved00;      // +0x00
    FreePoolNode_t* m_pHead;    // +0x08
    uint64_t m_Reserved10;      // +0x10
    uint64_t m_nCapacity;       // +0x18
};

void FreePoolList(FreePoolList_t* pList, size_t nStride); // src: server.dll:0xb7f090
void DestroySubObject(void* pObj);                        // src: server.dll:0xb2d130

class CPoolDictOwner {
public:
    uint64_t m_Reserved00[8];
    FreePoolList_t* m_pPool;    // +0x40
    void* m_pExtra;             // +0x48

    void Reset(bool bKeepExtra);
};

void CPoolDictOwner::Reset(bool bKeepExtra) {
    FreePoolList_t* pPool = m_pPool;
    if (pPool) {
        FreePoolNode_t* pNode;
        do {
            pNode = pPool->m_pHead;
            if (pNode) {
                pPool->m_pHead = pNode->m_pNext;
                g_pMemAlloc->Free(pNode);
            }
        } while (pNode);
        pPool->m_nCapacity = 0x40;
        FreePoolList(pPool, 0x38);
        m_pPool = nullptr;
    }
    if (m_pExtra && !bKeepExtra) {
        DestroySubObject(m_pExtra);
        m_pExtra = nullptr;
    }
}
