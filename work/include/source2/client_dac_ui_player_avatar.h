#pragma once
// src: RTTI (.?AVCDAC_UI_PlayerAvatar@@, .?AVCPanel2D@panorama@@ in client.dll:0x1ac6b0)
//      str "hideBackground" @ 0xd39010, "fullSize" @ 0xd39020
// Canonical Source 2 CDAC_UI_PlayerAvatar header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"

class UnderlordID_t;
class CDAC_UI_PlayerAvatar : public panorama::CPanel2D {
public:
    // src: factory client.dll:0x1abc30 (0x30 bytes): both flags cleared, layout loaded, input disabled (p3).
    CDAC_UI_PlayerAvatar(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID), m_bHideBackground(false), m_bFullSize(false)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_player_avatar.xml", false, false);
        m_pPanel->SetAcceptsInput(false);
    }
    virtual ~CDAC_UI_PlayerAvatar() {}
    uint64_t m_nReserved20;    // +0x20
    bool m_bHideBackground;    // +0x28
    bool m_bFullSize;          // +0x29

    void SetUnderlord(UnderlordID_t id, int style, int variant); // src: guess - client.dll:0x1abd20
    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0x1ac6b0
};
static_assert(offsetof(CDAC_UI_PlayerAvatar, m_bHideBackground) == 0x28, "CDAC_UI_PlayerAvatar::m_bHideBackground");
static_assert(offsetof(CDAC_UI_PlayerAvatar, m_bFullSize) == 0x29, "CDAC_UI_PlayerAvatar::m_bFullSize");
static_assert(sizeof(CDAC_UI_PlayerAvatar) == 0x30, "CDAC_UI_PlayerAvatar size");
