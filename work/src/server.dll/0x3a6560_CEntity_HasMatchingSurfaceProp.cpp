// src: RTTI (CDevtestHierarchy / CBaseEntity physics surface check, server.dll:0x3a6560)
#include <stdint.h>

struct CSurfacePropEntry {
    uint8_t m_aEntryPrefix[0x10];
    int32_t m_nSurfacePropId;  // +0x10
    int32_t m_nEntryTail;      // +0x14 (stride 0x18)
};

struct CSurfacePropTable {
    uint8_t m_aTablePrefix[0x28];
    const CSurfacePropEntry* m_pEntries; // +0x28
};

struct CMaterialInfoView {
    uint8_t m_aMatPrefix[0x10];
    int32_t m_nSurfaceIndex;   // +0x10
};

class CMaterialLookupView {
public:
    void** m_pVTable;

    const CMaterialInfoView* GetMaterialInfo(uint32_t nHandle, int32_t nFlags) {
        typedef const CMaterialInfoView* (*FnV08)(CMaterialLookupView*, uint32_t, int32_t);
        return reinterpret_cast<FnV08>(m_pVTable[0x08 / 8])(this, nHandle, nFlags);
    }
};

class CPhysSystemView {
public:
    void** m_pVTable;

    CMaterialLookupView* GetMaterialLookup() {
        typedef CMaterialLookupView* (*FnV88)(CPhysSystemView*);
        return reinterpret_cast<FnV88>(m_pVTable[0x88 / 8])(this);
    }
};

class CPhysShapeView {
public:
    void** m_pVTable;

    void GetMaterialHandle(uint32_t* pOutHandle) {
        typedef void (*FnV3F0)(CPhysShapeView*, uint32_t*);
        reinterpret_cast<FnV3F0>(m_pVTable[0x3f0 / 8])(this, pOutHandle);
    }
};

class CPhysCollectionView {
public:
    void** m_pVTable;

    int32_t GetShapeCount() {
        typedef int32_t (*FnV60)(CPhysCollectionView*);
        return reinterpret_cast<FnV60>(m_pVTable[0x60 / 8])(this);
    }

    CPhysShapeView* GetShape(int32_t nIndex) {
        typedef CPhysShapeView* (*FnV70)(CPhysCollectionView*, int32_t);
        return reinterpret_cast<FnV70>(m_pVTable[0x70 / 8])(this, nIndex);
    }
};

struct CPhysObjectView {
    uint8_t m_aPhysPrefix[0x250];
    CPhysCollectionView* m_pCollection; // +0x250
};

class CBodySceneInner {
public:
    void** m_pVTable;

    CPhysObjectView* GetPhysObject() {
        typedef CPhysObjectView* (*FnV48)(CBodySceneInner*);
        return reinterpret_cast<FnV48>(m_pVTable[0x48 / 8])(this);
    }
};

struct CBodyComponentRef {
    void* m_pOwner;
    CBodySceneInner* m_pInner; // +0x08
};

extern CPhysSystemView* g_pPhysSystem;
extern CSurfacePropTable* g_pSurfaceProps;
extern int32_t g_nSurfacePropA;
extern int32_t g_nSurfacePropB;
extern int32_t g_nSurfacePropC;

class CEntitySurfaceCheck {
public:
    uint8_t m_aEntityPrefix[0x38];
    CBodyComponentRef* m_pBodyComponent; // +0x38

    bool HasMatchingSurfaceProp();
};

bool CEntitySurfaceCheck::HasMatchingSurfaceProp() {
    if (!m_pBodyComponent) {
        return false;
    }
    CPhysObjectView* pPhys = m_pBodyComponent->m_pInner->GetPhysObject();
    if (!pPhys) {
        return false;
    }
    CPhysCollectionView* pColl = pPhys->m_pCollection;
    if (!pColl) {
        return false;
    }
    int32_t nCount = pColl->GetShapeCount();
    for (int32_t i = 0; i < nCount; ++i) {
        CPhysShapeView* pShape = pColl->GetShape(i);
        uint32_t nHandle;
        pShape->GetMaterialHandle(&nHandle);
        CMaterialLookupView* pLookup = g_pPhysSystem->GetMaterialLookup();
        const CMaterialInfoView* pMat = pLookup->GetMaterialInfo(nHandle, 0);
        int32_t nProp = g_pSurfaceProps->m_pEntries[pMat->m_nSurfaceIndex].m_nSurfacePropId;
        if (g_nSurfacePropA == nProp || g_nSurfacePropB == nProp || g_nSurfacePropC == nProp) {
            return true;
        }
    }
    return false;
}
