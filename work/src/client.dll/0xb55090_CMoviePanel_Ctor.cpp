// src: RTTI (.?AVCMoviePanel@panorama@@ in client.dll, vtable 0xccf3e0),
//      CSmartPtr<CPanoramaVideoPlayer> from 0xb55e80_CMoviePanel_Dtor.cpp.
// Reconstructed panorama::CMoviePanel::CMoviePanel (client.dll:0xb55090, 613 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "include/w252_refcount.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

class IVideoPlayer {
public:
    virtual ~IVideoPlayer() {}
};

namespace panorama {

extern CPanoramaSymbol g_symMoviePanel;   // src: client.dll:0x104cdb0
extern CPanoramaSymbol g_symMovieEvtA;    // src: client.dll:0x104c35c
extern CPanoramaSymbol g_symMovieEvtB;    // src: client.dll:0x104c1e8
extern CPanoramaSymbol g_symMovieEvtC;    // src: client.dll:0x104c1ec
extern CPanoramaSymbol g_symMovieEvtD;    // src: client.dll:0x104c130
extern CPanoramaSymbol g_symMovieEvtE;    // src: client.dll:0x104c134

class CPanoramaVideoPlayer : public CRefCounted1<IVideoPlayer> {
};

struct CMovieUtlBuffer {
    CMovieUtlBuffer(int growSize = 0, int initSize = 0, int nFlags = 0); // src: client.dll:0xc10180

    void* m_pMemory;        // +0x00
    int32_t m_nAllocCount;  // +0x08
    int32_t m_nGrowSize;    // +0x0c
    int32_t m_nGet;         // +0x10
    int32_t m_nPut;         // +0x14
    uint8_t m_nError;       // +0x18
    uint8_t m_nFlags;       // +0x19
    uint8_t m_nReserved;    // +0x1a
    int32_t m_nTab;         // +0x1c
    int32_t m_nMaxPut;      // +0x20
    int32_t m_nOffset;      // +0x24
    void* m_GetOverflowFunc;// +0x28
    void* m_PutOverflowFunc;// +0x30
    uint8_t m_bBigEndian;   // +0x38 (CByteswap)
    uint8_t m_bSwapBytes;   // +0x39
};
static_assert(sizeof(CMovieUtlBuffer) == 0x40, "CMovieUtlBuffer size");

class CMoviePanel : public CPanel2D {
public:
    CMoviePanel(CPanel2D* pParent, const char* pchPanelID);
    ~CMoviePanel() override;

    static bool OnMovieEventA(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb59e80
    static bool OnMovieEventB(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb59870
    static bool OnMovieEventC(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb59bf0
    static bool OnMovieEventD(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb58f00
    static bool OnMovieEventE(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb58d30

    CSmartPtr<CPanoramaVideoPlayer> m_pVideoPlayer; // +0x20
    uint16_t m_nField28;                            // +0x28
    CMovieUtlBuffer m_bufMovie;                     // +0x30
    void* m_pMovieFile;                             // +0x70
    int32_t m_nField78;                             // +0x78
    uint16_t m_nField7C;                            // +0x7c
    float m_flVolume;                               // +0x80
};
static_assert(sizeof(CMoviePanel) == 0x88, "CMoviePanel size");

// client.dll:0xb55090 (613 B)
CMoviePanel::CMoviePanel(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID, 2),
      m_nField28(0),
      m_bufMovie(0, 0, 0),
      m_pMovieFile(nullptr),
      m_nField78(0),
      m_nField7C(0),
      m_flVolume(1.0f) {
    m_pVideoPlayer = nullptr;
    m_pPanel->RegisterForReadyEvents(true);
    if (!UIEngine()->HaveEventHandlersRegisteredForType(g_symMoviePanel)) {
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symMovieEvtA, g_symMoviePanel,
                UtlMakeDelegate(&CMoviePanel::OnMovieEventA), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symMovieEvtB, g_symMoviePanel,
                UtlMakeDelegate(&CMoviePanel::OnMovieEventB), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symMovieEvtC, g_symMoviePanel,
                UtlMakeDelegate(&CMoviePanel::OnMovieEventC), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symMovieEvtD, g_symMoviePanel,
                UtlMakeDelegate(&CMoviePanel::OnMovieEventD), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symMovieEvtE, g_symMoviePanel,
                UtlMakeDelegate(&CMoviePanel::OnMovieEventE), false);
        }
    }
}

} // namespace panorama
