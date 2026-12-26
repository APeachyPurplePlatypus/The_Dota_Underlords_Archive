// src: RTTI (.?AVCNavArea@@, server.dll:0xa4cee0, 128 B)
#include <cstdint>
#include <new>

class CNavMesh_a4cee0;

class CNavArea {
public:
    CNavArea(CNavMesh_a4cee0* pMesh);

    uint32_t m_aAreaFields[0x21];
    uint32_t m_nAttributes;
};
static_assert(__builtin_offsetof(CNavArea, m_nAttributes) == 0x84, "attr");

class CNavMesh_a4cee0 {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual CNavArea* CreateArea(CNavArea* pRecycled) = 0; // +0x18 (slot 3)
};

extern CNavMesh_a4cee0* g_pNavMesh_a4cee0;

struct CNavAreaPool_a4cee0 {
    uint64_t m_aPoolFields[0x11];
    int32_t m_nCount;
    uint32_t m_nReserved;
    CNavArea** m_ppAreas;
};
static_assert(__builtin_offsetof(CNavAreaPool_a4cee0, m_nCount) == 0x88, "cnt");
static_assert(__builtin_offsetof(CNavAreaPool_a4cee0, m_ppAreas) == 0x90, "arr");

struct CNavAreaAllocator_a4cee0 {
    uint64_t m_nField00;
    CNavAreaPool_a4cee0* m_pPool;

    CNavArea* AllocArea();
};

CNavArea* CNavAreaAllocator_a4cee0::AllocArea() {
    CNavAreaPool_a4cee0* pPool = m_pPool;
    CNavArea* pArea;
    if (pPool->m_nCount != 0) {
        pArea = pPool->m_ppAreas[pPool->m_nCount - 1];
        pPool->m_nCount -= 1;
        ::new (pArea) CNavArea(g_pNavMesh_a4cee0);
        g_pNavMesh_a4cee0->CreateArea(pArea);
    } else {
        pArea = g_pNavMesh_a4cee0->CreateArea(nullptr);
    }
    pArea->m_nAttributes |= 0x200u;
    return pArea;
}
