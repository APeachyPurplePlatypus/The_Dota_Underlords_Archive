// src: RTTI (.?AVCMoviePlayer@panorama@@, vtable client.dll:0xcce0e0 slot 46 +0x170, 0xb5b0b0, 164 B);
//      str "Fullscreen" (client.dll:0xd4b500);
//      uses canonical source2/panorama/iuipanel.h and source2/panorama/panel2d.h.
// guess: helper and member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

class CLazyPanoramaSymbol {
public:
    CPanoramaSymbol& Resolve(); // src: client.dll:0xaff520

    CPanoramaSymbol& Get() {
        if (m_Sym.m_nId != 0xffff) {
            return m_Sym;
        }
        return Resolve();
    }

    CPanoramaSymbol m_Sym; // +0x00
};

extern CLazyPanoramaSymbol g_symMovieFullscreen; // src: client.dll:0x1123580

class CMoviePlayer : public CPanel2D {
public:
    IUIPanel* GetDefaultInputFocus() override; // src: client.dll:0xb5b0b0 (164 B, slot 46)

    uint64_t m_nUnk20;        // +0x20
    uint64_t m_nUnk28;        // +0x28
    uint64_t m_nUnk30;        // +0x30
    uint64_t m_nUnk38;        // +0x38
    uint64_t m_nUnk40;        // +0x40
    uint64_t m_nUnk48;        // +0x48
    uint64_t m_nUnk50;        // +0x50
    uint64_t m_nUnk58;        // +0x58
    CPanel2D* m_pFocusTarget; // +0x60
    uint64_t m_nUnk68;        // +0x68
    uint64_t m_nUnk70;        // +0x70
    uint64_t m_nUnk78;        // +0x78
    uint64_t m_nUnk80;        // +0x80
    CPanel2D* m_pControls;    // +0x88
    uint64_t m_nUnk90;        // +0x90
    uint64_t m_nUnk98;        // +0x98
    uint64_t m_nUnka0;        // +0xa0
    uint64_t m_nUnka8;        // +0xa8
    uint64_t m_nUnkb0;        // +0xb0
    uint64_t m_nUnkb8;        // +0xb8
    uint32_t m_nUnkc0;        // +0xc0
    int32_t m_nState;         // +0xc4
    bool m_bUnkc8;            // +0xc8
    bool m_bAllowFullscreen;  // +0xc9
};
static_assert(offsetof(CMoviePlayer, m_pFocusTarget) == 0x60, "m_pFocusTarget");
static_assert(offsetof(CMoviePlayer, m_pControls) == 0x88, "m_pControls");
static_assert(offsetof(CMoviePlayer, m_nState) == 0xc4, "m_nState");
static_assert(offsetof(CMoviePlayer, m_bAllowFullscreen) == 0xc9, "m_bAllowFullscreen");

IUIPanel* CMoviePlayer::GetDefaultInputFocus() {
    if (m_nState == 2 && m_pControls->m_pPanel->HasClass(g_symMovieFullscreen.Get())) {
        return m_pFocusTarget->UIPanel();
    }
    if (m_bAllowFullscreen && !m_pPanel->HasClass("Fullscreen")) {
        return m_pControls->UIPanel();
    }
    return nullptr;
}

} // namespace panorama
