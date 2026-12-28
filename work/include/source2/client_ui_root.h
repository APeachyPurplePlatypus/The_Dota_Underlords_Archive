#pragma once
// src: RTTI (.?AVCUI_Root@@, .?AVCPanel2D@panorama@@, .?AVCGameEventListener@@ in client.dll:0x943b80)
// Canonical Source 2 CUI_Root header (reads panorama_panel2d.h & gameeventlistener.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"
#include "gameeventlistener.h"

class CUI_Root : public panorama::CPanel2D, public CGameEventListener {
public:
    CUI_Root(panorama::CPanel2D* pParent, const char* pszID); // src: client.dll:0x943630
    ~CUI_Root() override; // src: client.dll:0x943aa0
    int32_t m_nWatchedEventId; // +0x30 (+0x10 from CGameEventListener at +0x20)
    // Three null pointers set by the constructor client.dll:0x943630; the destructor 0x943aa0 does not release them.
    union { void* m_pUnk38; void* m_pRootUnk38; class CUI_PopupManager* m_pPopupManager; }; // +0x38 the popup manager (client.dll:0x1d948d gives it to a new popup)
    union { void* m_pUnk40; void* m_pRootUnk40; class CUI_TooltipManager* m_pTooltipManager; }; // +0x40 the tooltip manager (client.dll:0x235b0f calls its handler 0x947490)
    union { void* m_pUnk48; void* m_pRootUnk48; }; // +0x48

    void HandleWatchedEvent(); // src: client.dll:0x943bc0
    void FireGameEvent(IGameEvent* pEvent) override; // src: client.dll:0x943b80
};
static_assert(offsetof(CUI_Root, m_nWatchedEventId) == 0x30, "CUI_Root::m_nWatchedEventId");
static_assert(sizeof(CUI_Root) == 0x50, "CUI_Root size"); // the second base of CDAC_UI_Hud is at +0x50 (client.dll:0x14e74d)
