#pragma once
// The global stack of render views and the matrices of its top view.
// src: server.dll:0x4021b0 and 0x402340 (CRenderGameSystem::Push3DView, Push2DView) and their client twins
#include "tier1/utlstack.h"
#include "view_setup.h"

// guess: name; member order as in the view stack of the public SDK's renderer. A view set-up, its three matrices and two flags
struct CRenderViewEntry {
    CViewSetup m_View;                 // +0x000
    VMatrix m_matWorldToView; // +0x8a0
    VMatrix m_matViewToProj;  // +0x8e0
    VMatrix m_matWorldToProj; // +0x920
    bool m_bIs2D;                      // +0x960
    bool m_bOrthoView;                 // +0x961
};
static_assert(offsetof(CRenderViewEntry, m_matWorldToView) == 0x8a0, "CRenderViewEntry::m_matWorldToView");
static_assert(offsetof(CRenderViewEntry, m_matViewToProj) == 0x8e0, "CRenderViewEntry::m_matViewToProj");
static_assert(offsetof(CRenderViewEntry, m_matWorldToProj) == 0x920, "CRenderViewEntry::m_matWorldToProj");
static_assert(offsetof(CRenderViewEntry, m_bIs2D) == 0x960, "CRenderViewEntry::m_bIs2D");
static_assert(sizeof(CRenderViewEntry) == 0x970, "CRenderViewEntry size");

typedef CUtlStack<CRenderViewEntry> CRenderViewStack; // guess: name; Push is server.dll:0x411fd0, the destructor 0x411e70
static_assert(sizeof(CRenderViewStack) == 0x20, "CRenderViewStack size");

// guess: the four names
extern CRenderViewStack g_RenderViewStack; // src: server.dll:0x11f4068, client.dll:0x10abac8
extern VMatrix g_matCurrentWorldToView;    // src: server.dll:0x11f3fa8, client.dll:0x10aba08
extern VMatrix g_matCurrentViewToProj;     // src: server.dll:0x11f3fe8, client.dll:0x10aba48
extern VMatrix g_matCurrentWorldToProj;    // src: server.dll:0x11f4028, client.dll:0x10aba88

// Fills the matrices of a view and returns its aspect ratio. guess: name
float ComputeRenderViewMatrices(VMatrix* pWorldToView, VMatrix* pViewToProj, VMatrix* pWorldToProj, const CViewSetup& view); // src: server.dll:0x401dd0, client.dll:0x2c4d10
