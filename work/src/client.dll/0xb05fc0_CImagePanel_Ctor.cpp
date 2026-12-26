// src: RTTI (.?AVCImagePanel@panorama@@ in client.dll), client.dll:0xb05fc0 (490 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_symImageEventA; // src: client.dll:0x104c3a8
extern CPanoramaSymbol g_symImageEventB; // src: client.dll:0x104ba48
extern CPanoramaSymbol g_symImageEventC; // src: client.dll:0x104ba4c
extern CPanoramaSymbol g_symImageEventD; // src: client.dll:0x104c1e8
extern CPanoramaSymbol g_symImageEventE; // src: client.dll:0x104c1ec

class CImagePanel : public CPanel2D {
public:
    CImagePanel(CPanel2D* pParent, const char* pchPanelID);
    ~CImagePanel() override;

    bool OnImageEventA(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xb08090
    bool OnImageEventB(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xb08440
    bool OnImageEventC(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xb07c60
    bool OnImageEventD(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xb083b0
    bool OnImageEventE(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xb08530

    int32_t m_nField20;       // +0x20
    int32_t m_nField24;       // +0x24
    void* m_pField28;         // +0x28
    void* m_pField30;         // +0x30
    int32_t m_nField38;       // +0x38
    int32_t m_nField3C;       // +0x3c
    void* m_pField40;         // +0x40
    int32_t m_nField48;       // +0x48
    int32_t m_nField4C;       // +0x4c
    int32_t m_nField50;       // +0x50
    int32_t m_nField54;       // +0x54
    float m_flField58;        // +0x58
    uint32_t m_nField5C;      // +0x5c
    void* m_pField60;         // +0x60
    void* m_pField68;         // +0x68
    void* m_pField70;         // +0x70
    void* m_pField78;         // +0x78
    void* m_pField80;         // +0x80
    int32_t m_nField88;       // +0x88
    bool m_bField8C;          // +0x8c
    bool m_bField8D;          // +0x8d
    bool m_bField8E;          // +0x8e
    bool m_bField8F;          // +0x8f
    bool m_bField90;          // +0x90
    void* m_pField98;         // +0x98
    void* m_pFieldA0;         // +0xa0
    bool m_bFieldA8;          // +0xa8
    void* m_pFieldB0;         // +0xb0
    void* m_pFieldB8;         // +0xb8
    void* m_pFieldC0;         // +0xc0
    void* m_pFieldC8;         // +0xc8
    void* m_pFieldD0;         // +0xd0
};

// client.dll:0xb05fc0 (490 B)
CImagePanel::CImagePanel(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID, 2) {
    m_nField48 = -1;
    m_nField4C = -1;
    m_pField40 = nullptr;
    m_bField8C = false;
    m_nField88 = 0;
    m_pField98 = nullptr;
    m_pFieldA0 = nullptr;
    m_pFieldC8 = nullptr;
    m_pField28 = nullptr;
    m_pFieldD0 = nullptr;
    m_pField30 = nullptr;
    m_nField38 = 0;
    m_bField90 = false;
    m_pFieldB0 = nullptr;
    m_pFieldB8 = nullptr;
    m_pFieldC0 = nullptr;
    m_nField50 = -1;
    m_nField54 = -1;
    m_flField58 = -1.0f;
    m_nField20 = 1;
    m_nField24 = 0;
    m_bFieldA8 = true;

    m_pPanel->RegisterForReadyEvents(true);

    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symImageEventA, this, UtlMakeDelegate(this, &CImagePanel::OnImageEventA));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symImageEventB, this, UtlMakeDelegate(this, &CImagePanel::OnImageEventB));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symImageEventC, this, UtlMakeDelegate(this, &CImagePanel::OnImageEventC));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symImageEventD, this, UtlMakeDelegate(this, &CImagePanel::OnImageEventD));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symImageEventE, this, UtlMakeDelegate(this, &CImagePanel::OnImageEventE));
    }
}

} // namespace panorama
