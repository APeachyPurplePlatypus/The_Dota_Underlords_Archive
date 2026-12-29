// src: RTTI (.?AVCRenderGameSystem@@ in client.dll & server.dll, vtable slot 43: client.dll:0x2c5350, server.dll:0x402410);
//      imp:tier0.dll!g_pMemAlloc; uses render_view_stack.h and server_rendergamesystem.h.
// Canonical recipe: MSVC 14.29.30148 --profile valve (/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/render_view_stack.h"
#include "source2/server_rendergamesystem.h"

// src: guess - contiguous .data view stack state (client.dll:0x10aba08..0x10abae8, server.dll:0x11f3fa8..0x11f4088)
struct CRenderViewStackState {
    VMatrix m_matCurrentWorldToView; // +0x00
    VMatrix m_matCurrentViewToProj;  // +0x40
    VMatrix m_matCurrentWorldToProj; // +0x80
    CRenderViewStack m_ViewStack;    // +0xc0

    void PopView() {
        bool bRestore = m_ViewStack.Count() > 1;
        m_ViewStack.Pop();
        if (bRestore && !m_ViewStack.Top().m_bIs2D) {
            m_matCurrentWorldToView = m_ViewStack.Top().m_matWorldToView;
            m_matCurrentViewToProj = m_ViewStack.Top().m_matViewToProj;
            m_matCurrentWorldToProj = m_ViewStack.Top().m_matWorldToProj;
        }
    }
};
static_assert(offsetof(CRenderViewStackState, m_ViewStack) == 0xc0, "CRenderViewStackState::m_ViewStack");

extern CRenderViewStackState g_RenderViewState; // src: client.dll:0x10aba08, server.dll:0x11f3fa8

// client.dll:0x2c5350, server.dll:0x402410 (364 B, vtable slot 43)
void CRenderGameSystem::PopView() {
    g_RenderViewState.PopView();
}
