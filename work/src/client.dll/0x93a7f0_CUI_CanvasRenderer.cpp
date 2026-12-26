// src: RTTI (.?AVCUI_CanvasRenderer@@ in client.dll:0x93a7f0)
// Reconstructed CUI_CanvasRenderer::~CUI_CanvasRenderer.

#include "../../include/source2/client_ui_canvas_renderer.h"

CUI_CanvasRenderer::~CUI_CanvasRenderer() {
    ICanvasDrawCommand* pCmd = m_pCmdHead;
    m_pCmdHead = nullptr;
    while (pCmd) {
        ICanvasDrawCommand* pNext = pCmd->m_pNext;
        delete pCmd;
        pCmd = pNext;
    }
    m_ppCmdTail = &m_pCmdHead;
}
