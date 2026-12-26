#pragma once
// src: RTTI (.?AVCRender@@ in server.dll, COL off=0x0);
//      imp:tier0.dll!g_pMemAlloc;
//      reads tier0_memalloc.h & mathlib_types.h read-only.
// Standalone Source 2 server CRender header.

#include <stddef.h>
#include <stdint.h>

#include "tier0_memalloc.h"
#include "mathlib_types.h"

struct CRenderViewMatrix {
    float m_flValues[16]; // +0x00..+0x40
};
static_assert(sizeof(CRenderViewMatrix) == 0x40, "CRenderViewMatrix size");

void Server_RenderMatrixCopy(CRenderViewMatrix& dst, const CRenderViewMatrix& src); // src: server.dll:0xb90010

struct CRenderViewSetup {
    void CopyFrom(const CRenderViewSetup& src); // src: server.dll:0x402730

    uint64_t m_aPrefix[110]; // +0x000..+0x370
    int32_t m_nX;            // +0x370
    int32_t m_nReserved374;  // +0x374
    int32_t m_nY;            // +0x378
    int32_t m_nReserved37c;  // +0x37c
    int32_t m_nWidth;        // +0x380
    int32_t m_nReserved384;  // +0x384
    int32_t m_nHeight;       // +0x388
    int32_t m_nReserved38c;  // +0x38c
    uint64_t m_aPostRect[24];// +0x390..+0x450
    float m_flAspectRatio;   // +0x450; 0: width / height
    uint32_t m_nReserved454; // +0x454
    uint64_t m_aPostAspect[19]; // +0x458..+0x4f0
};
static_assert(offsetof(CRenderViewSetup, m_nX) == 0x370, "CRenderViewSetup::m_nX");
static_assert(offsetof(CRenderViewSetup, m_nY) == 0x378, "CRenderViewSetup::m_nY");
static_assert(offsetof(CRenderViewSetup, m_nWidth) == 0x380, "CRenderViewSetup::m_nWidth");
static_assert(offsetof(CRenderViewSetup, m_nHeight) == 0x388, "CRenderViewSetup::m_nHeight");
static_assert(offsetof(CRenderViewSetup, m_flAspectRatio) == 0x450, "CRenderViewSetup::m_flAspectRatio");
static_assert(sizeof(CRenderViewSetup) == 0x4f0, "CRenderViewSetup size");

// Fills the matrices of a view and returns its aspect ratio. guess: name
float ComputeRenderViewMatrices(
    CRenderViewMatrix* pWorldToView,
    CRenderViewMatrix* pViewToProjection,
    CRenderViewMatrix* pWorldToProjection,
    const CRenderViewSetup& view); // src: client.dll:0x2c4d10, server.dll:0x401dd0

struct CRenderViewMem {
    ~CRenderViewMem() {
        Purge();
    }

    void Purge() {
        if ((m_nGrowSize & 0xC0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    uint32_t m_nGrowSize;       // +0x0c
};
static_assert(sizeof(CRenderViewMem) == 0x10, "CRenderViewMem size");

struct CRenderViewVec {
    ~CRenderViewVec() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int32_t m_Size;          // +0x00
    CRenderViewMem m_Memory; // +0x08
};
static_assert(sizeof(CRenderViewVec) == 0x18, "CRenderViewVec size");

struct CRenderViewAux {
    ~CRenderViewAux(); // src: server.dll:0x4235b0

    uint64_t m_aAuxBody[114]; // +0x000..+0x390
};
static_assert(sizeof(CRenderViewAux) == 0x390, "CRenderViewAux size");

struct CRenderViewStackEntry {
    CRenderViewSetup m_View;                       // +0x000..+0x4f0
    CRenderViewVec m_SubItems;                     // +0x4f0..+0x508
    uint64_t m_nReserved508;                       // +0x508..+0x510
    CRenderViewAux m_Aux;                          // +0x510..+0x8a0
    CRenderViewMatrix m_matrixWorldToView;         // +0x8a0..+0x8e0
    CRenderViewMatrix m_matrixViewToProjection;    // +0x8e0..+0x920
    CRenderViewMatrix m_matrixWorldToProjection;   // +0x920..+0x960
    bool m_bIs2DView;                              // +0x960
    bool m_bNoDraw;                                // +0x961
    uint16_t m_nAlign962;                          // +0x962
    uint32_t m_nAlign964;                          // +0x964
    uint64_t m_nAlign968;                          // +0x968
};
static_assert(offsetof(CRenderViewStackEntry, m_SubItems) == 0x4f0, "m_SubItems");
static_assert(offsetof(CRenderViewStackEntry, m_Aux) == 0x510, "m_Aux");
static_assert(offsetof(CRenderViewStackEntry, m_matrixWorldToView) == 0x8a0, "m_matrixWorldToView");
static_assert(offsetof(CRenderViewStackEntry, m_matrixViewToProjection) == 0x8e0, "m_matrixViewToProjection");
static_assert(offsetof(CRenderViewStackEntry, m_matrixWorldToProjection) == 0x920, "m_matrixWorldToProjection");
static_assert(offsetof(CRenderViewStackEntry, m_bIs2DView) == 0x960, "m_bIs2DView");
static_assert(offsetof(CRenderViewStackEntry, m_bNoDraw) == 0x961, "m_bNoDraw");
static_assert(sizeof(CRenderViewStackEntry) == 0x970, "CRenderViewStackEntry size");

struct CViewStackArray {
    int32_t AddToTail(); // src: server.dll:0x411fd0

    CRenderViewStackEntry& Top() {
        return m_pMemory[m_Size - 1];
    }

    void Pop() {
        m_pMemory[m_Size - 1].~CRenderViewStackEntry();
        --m_Size;
    }

    CRenderViewStackEntry* m_pMemory; // +0x00 (+0xc8)
    int32_t m_nAllocationCount;       // +0x08 (+0xd0)
    int32_t m_nGrowSize;              // +0x0c (+0xd4)
    int32_t m_Size;                   // +0x10 (+0xd8)
    int32_t m_nReserved14;            // +0x14 (+0xdc)
};
static_assert(offsetof(CViewStackArray, m_Size) == 0x10, "CViewStackArray::m_Size");

class CRender {
public:
    virtual bool ScreenTransform(const Vector& vWorld, Vector* pScreen); // slot 0 (+0x00)
    virtual bool WorldToScreen(const Vector& vWorld, Vector* pScreen);   // slot 1 (+0x08), server.dll:0x4036f0 (198 B)
    virtual void Push3DView(
        const CRenderViewSetup& view,
        int32_t nFlags,
        void* pRenderTarget,
        void* pFrustum);                                                 // slot 2 (+0x10), client.dll:0x2c5520 (366 B)
    virtual void Push2DView(
        const CRenderViewSetup& view,
        int32_t nFlags,
        void* pRenderTarget,
        void* pFrustum);                                                 // slot 3 (+0x18), server.dll:0x4033b0 (198 B)
    virtual void PopView(void* pFrustum);                                // slot 4 (+0x20), server.dll:0x403480 (362 B)

    CRenderViewMatrix m_matrixWorldToView;       // +0x08..+0x48
    CRenderViewMatrix m_matrixViewToProjection;  // +0x48..+0x88
    CRenderViewMatrix m_matrixWorldToProjection; // +0x88..+0xc8
    CViewStackArray m_ViewStack;                 // +0xc8..+0xe0
};
static_assert(offsetof(CRender, m_matrixWorldToView) == 0x08, "CRender::m_matrixWorldToView");
static_assert(offsetof(CRender, m_matrixViewToProjection) == 0x48, "CRender::m_matrixViewToProjection");
static_assert(offsetof(CRender, m_matrixWorldToProjection) == 0x88, "CRender::m_matrixWorldToProjection");
static_assert(offsetof(CRender, m_ViewStack) == 0xc8, "CRender::m_ViewStack");
