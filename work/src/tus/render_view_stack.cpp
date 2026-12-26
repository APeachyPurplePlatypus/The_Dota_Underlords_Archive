// The stack of render views: its container functions, the assignment of a view set-up and the two functions that push a view.
// src: server.dll:0x4021b0 and 0x402340 push on the global stack (server.dll:0x11f4068); types in render_view_stack.h and view_setup.h
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/render_view_stack.h"
#include "source2/server_rendergamesystem.h"

template int CRenderViewStack::Push();       // server.dll:0x411fd0 (573 B); the client (0x2d2b90) calls the constructor of the view set-up instead of expanding it
template CRenderViewStack::~CUtlStack();     // server.dll:0x411e70, client.dll:0x2d2a30 (342 B)

// server.dll:0x4021b0, client.dll:0x2c50f0 (389 B)
void CRenderGameSystem::Push3DView(const CViewSetup& view, uint32_t nFlags) {
    int i = g_RenderViewStack.Push();
    g_RenderViewStack[i].m_View = view; // the assignment is server.dll:0x402730
    g_RenderViewStack[i].m_bIs2D = false;
    g_RenderViewStack[i].m_bOrthoView = (nFlags & 8u) != 0;

    CViewSetup& topView = g_RenderViewStack[i].m_View;
    if (topView.m_flAspectRatio == 0.0f)
        topView.m_flAspectRatio = topView.m_nHeight != 0 ? (float)topView.m_nWidth / (float)topView.m_nHeight : 1.0f;

    CRenderViewEntry& top = g_RenderViewStack.Top();
    topView.m_flAspectRatio = ComputeRenderViewMatrices(&top.m_matWorldToView, &top.m_matViewToProj, &top.m_matWorldToProj, topView);

    g_matCurrentWorldToView = g_RenderViewStack.Top().m_matWorldToView;
    g_matCurrentViewToProj = g_RenderViewStack.Top().m_matViewToProj;
    g_matCurrentWorldToProj = g_RenderViewStack.Top().m_matWorldToProj;
}

// server.dll:0x402340, client.dll:0x2c5280 (200 B)
void CRenderGameSystem::Push2DView(const CViewSetup& view, uint32_t nFlags) {
    int i = g_RenderViewStack.Push();
    g_RenderViewStack[i].m_View = view;
    g_RenderViewStack[i].m_bIs2D = true;
    g_RenderViewStack[i].m_bOrthoView = (nFlags & 8u) != 0;
    g_RenderViewStack[i].m_matWorldToView = g_matCurrentWorldToView;
    g_RenderViewStack[i].m_matViewToProj = g_matCurrentViewToProj;
    g_RenderViewStack[i].m_matWorldToProj = g_matCurrentWorldToProj;
}
