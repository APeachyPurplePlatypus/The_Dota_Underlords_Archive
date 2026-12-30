#pragma once
// src: RTTI (.?AVCHTML@panorama@@, .?AVCPanel2D@panorama@@, .?AVIHTMLResponses@panorama@@ in client.dll)
// Canonical Source 2 panorama::CHTML header
// (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"
#include "tier1/functors.h"
#include "tier1/utlbuffer.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"
#include "panorama/file_open_dialog.h"
#include "panorama/html_form_focus.h"

namespace panorama {

// src: Steamworks SDK isteamhtmlsurface.h ISteamHTMLSurface::EHTMLKeyModifiers
enum EHTMLKeyModifiers {
    k_eHTMLKeyModifier_None = 0,
    k_eHTMLKeyModifier_AltDown = 1 << 0,
    k_eHTMLKeyModifier_CtrlDown = 1 << 1,
    k_eHTMLKeyModifier_ShiftDown = 1 << 2,
};

class IHTMLSurface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void RemoveBrowser(uint32_t unBrowserHandle);                                                    // slot 4 (+0x20): client.dll:0xb821c5
    virtual void LoadURL(uint32_t unBrowserHandle, const char* pchURL, const char* pchPostData);             // slot 5 (+0x28): client.dll:0xb847b9
    virtual void SetSize(uint32_t unBrowserHandle, uint32_t unWidth, uint32_t unHeight);                     // slot 6 (+0x30): client.dll:0xb8551c
    virtual void v07();
    virtual void Reload(uint32_t unBrowserHandle);                                                           // slot 8 (+0x40): client.dll:0xb827b1 (ISteamHTMLSurface order)
    virtual void v09(); virtual void v10();
    virtual void AddHeader(uint32_t unBrowserHandle, const char* pchKey, const char* pchValue);              // slot 11 (+0x58): client.dll:0xb84733
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void MouseMove(uint32_t unBrowserHandle, int x, int y);                                          // slot 16 (+0x80): client.dll:0xb80f3a (ISteamHTMLSurface order)
    virtual void v17();
    virtual void KeyDown(uint32_t unBrowserHandle, uint32_t nNativeKeyCode, uint32_t eHTMLKeyModifiers, bool bIsSystemKey); // slot 18 (+0x90): client.dll:0xb82c1e (ISteamHTMLSurface order)
    virtual void KeyUp(uint32_t unBrowserHandle, uint32_t nNativeKeyCode, uint32_t eHTMLKeyModifiers);       // slot 19 (+0x98): client.dll:0xb82ef1 (ISteamHTMLSurface order)
    virtual void v20();
    virtual void SetHorizontalScroll(uint32_t unBrowserHandle, uint32_t nAbsolutePixelScroll);               // slot 21 (+0xa8): client.dll:0xb8209e
    virtual void SetVerticalScroll(uint32_t unBrowserHandle, uint32_t nAbsolutePixelScroll);                 // slot 22 (+0xb0): client.dll:0xb820e0
    virtual void SetKeyFocus(uint32_t unBrowserHandle, bool bHasFocus);                                      // slot 23 (+0xb8)
    // The rest is in the order of the public Steamworks SDK, isteamhtmlsurface.h
    virtual void ViewSource(uint32_t unBrowserHandle);                  // slot 24
    virtual void CopyToClipboard(uint32_t unBrowserHandle);             // slot 25
    virtual void PasteFromClipboard(uint32_t unBrowserHandle);          // slot 26
    virtual void Find(uint32_t unBrowserHandle, const char* pchSearchStr, bool bCurrentlyInFind, bool bReverse); // slot 27
    virtual void StopFind(uint32_t unBrowserHandle);                    // slot 28
    virtual void GetLinkAtPosition(uint32_t unBrowserHandle, int x, int y); // slot 29
    virtual void SetCookie(const char* pchHostname, const char* pchKey, const char* pchValue, const char* pchPath, uint32_t nExpires, bool bSecure, bool bHTTPOnly); // slot 30
    virtual void SetPageScaleFactor(uint32_t unBrowserHandle, float flZoom, int nPointX, int nPointY); // slot 31 (+0xf8): client.dll:0xb811a3
    virtual void SetBackgroundMode(uint32_t unBrowserHandle, bool bBackgroundMode); // slot 32
    virtual void SetDPIScalingFactor(uint32_t unBrowserHandle, float flDPIScaling); // slot 33
    virtual void OpenDeveloperTools(uint32_t unBrowserHandle);          // slot 34
    virtual void AllowStartRequest(uint32_t unBrowserHandle, bool bAllowed); // slot 35
    virtual void JSDialogResponse(uint32_t unBrowserHandle, bool bResult); // slot 36 (+0x120): client.dll:0xb81578
};

// Results of the browser. src: public Steamworks SDK isteamhtmlsurface.h; the offsets are read in client.dll:0xb7fb30..0xb82402
struct HTML_BrowserReady_t {
    uint32_t unBrowserHandle;
};
struct HTML_CanGoBackAndForward_t {
    uint32_t unBrowserHandle;
    bool bCanGoBack;
    bool bCanGoForward;
};
struct HTML_CloseBrowser_t {
    uint32_t unBrowserHandle;
};
struct HTML_StartRequest_t {
    uint32_t unBrowserHandle;
    const char* pchURL;
    const char* pchTarget;
    const char* pchPostData;
    bool bIsRedirect;
};
static_assert(offsetof(HTML_StartRequest_t, bIsRedirect) == 0x20, "HTML_StartRequest_t::bIsRedirect");
struct HTML_FileOpenDialog_t {
    uint32_t unBrowserHandle;
    const char* pchTitle;
    const char* pchInitialFile;
};
struct HTML_FinishedRequest_t {
    uint32_t unBrowserHandle;
    const char* pchURL;
    const char* pchPageTitle;
};
struct HTML_OpenLinkInNewTab_t {
    uint32_t unBrowserHandle;
    const char* pchURL;
};
struct HTML_JSAlert_t {
    uint32_t unBrowserHandle;
    const char* pchMessage;
};
struct HTML_JSConfirm_t {
    uint32_t unBrowserHandle;
    const char* pchMessage;
};
struct HTML_URLChanged_t {
    uint32_t unBrowserHandle;
    const char* pchURL;
    const char* pchPostData;
    bool bIsRedirect;
    const char* pchPageTitle;
    bool bNewNavigation;
};
static_assert(offsetof(HTML_URLChanged_t, bNewNavigation) == 0x28, "HTML_URLChanged_t::bNewNavigation");
struct HTML_LinkAtPosition_t {
    uint32_t unBrowserHandle;
    uint32_t x;
    uint32_t y;
    const char* pchURL; // +0x10
    bool bInput;        // +0x18
    bool bLiveLink;     // +0x19
};
static_assert(offsetof(HTML_LinkAtPosition_t, bLiveLink) == 0x19, "HTML_LinkAtPosition_t::bLiveLink");

class IHTMLInputEngine { // the key code half of panorama/iuiinputengine.h IUIInputEngine
public:
    virtual void Unk_00();
    virtual uint16_t GetNativeKeyCode(int32_t nKeyCode); // slot 1 (+0x08) guess: name (key code range conversion, client.dll:0xb82edd)
};

class IHTMLUIEngine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual IHTMLInputEngine* UIInputEngine(); // slot 19 (+0x98): panorama/iuiengine.h IUIEngine::UIInputEngine
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76();
    virtual IHTMLSurface* GetHTMLSurface(); // slot 77 (+0x268)
};

class IHTMLPanelOps {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154();
    virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164();
    virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169();
    virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174();
    virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184();
    virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189();
    virtual void v190(); virtual void v191(); virtual void v192();
    virtual bool BHasKeyFocus(); // slot 193 (+0x608)
};

class IHTMLResponses {
public:
    virtual void v00();
};

// Streaming texture interface used by CHTML / CTexturePanel (client.dll:0xb847d8, 0xb84a9b, 0xb84ab4).
// guess: interface and uncalled slot names
class IUIHTMLTexture : public IRefCounted {
public:
    virtual void GetTextureWidth() = 0;             // slot 2 (+0x10)
    virtual void GetTextureHeight() = 0;            // slot 3 (+0x18)
    virtual void GetTextureFormat() = 0;            // slot 4 (+0x20)
    virtual void GetTextureFlags() = 0;             // slot 5 (+0x28)
    virtual void LockTextureData() = 0;             // slot 6 (+0x30)
    virtual void UnlockTextureData() = 0;           // slot 7 (+0x38)
    virtual void ReleaseTextureResources() = 0;     // slot 8 (+0x40)
    virtual bool BCanUploadTexture() = 0;           // slot 9 (+0x48): client.dll:0xb84a9b
    virtual void ResetTextureState() = 0;           // slot 10 (+0x50)
    virtual int UploadTextureData(const void* pData) = 0; // slot 11 (+0x58): client.dll:0xb84ab4
};

extern IHTMLUIEngine* g_pHTMLUIEngine; // src: client.dll:0x1121670

class CHTML : public CPanel2D, public IHTMLResponses {
public:
    struct ScrollAnim_t {       // +0x3f8 (vertical), +0x410 (horizontal); guess: names
        float m_flOffset;       // +0x00
        bool m_bActive;         // +0x04
        double m_flStartTime;   // +0x08
        float m_flTarget;       // +0x10
    };
    static_assert(sizeof(ScrollAnim_t) == 0x18, "CHTML::ScrollAnim_t size");

    struct CubicBezierPt_t {    // guess: names (4-point cubic Bezier easing curve at +0x450 and +0x4e8)
        float m_flX;
        float m_flY;
    };
    static_assert(sizeof(CubicBezierPt_t) == 0x08, "CHTML::CubicBezierPt_t size");

    IUIHTMLTexture* m_pTexture;      // +0x028 guess: name (Release() slot 1 in OpenURL 0xb847d8)
    IUIHTMLTexture* m_pSecondaryTexture; // +0x030 guess: name
    IUIHTMLTexture* m_pPopupTexture; // +0x038 guess: name (client.dll:0xb84a82)
    int32_t m_nTextureID;            // +0x040 guess: name
    uint8_t m_Opaque44[0x34d];       // +0x044..+0x391 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_bBrowserReady (+0x391)
    bool m_bBrowserReady;            // +0x391 guess: name
    CPanel2D* m_pTexturePanel;       // +0x398 guess: name
    uint8_t m_Opaque3A0[8];          // +0x3a0..+0x3a8 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_nDesiredWidth (+0x3a8)
    int32_t m_nDesiredWidth;         // +0x3a8 guess: name
    int32_t m_nDesiredHeight;        // +0x3ac guess: name
    int32_t m_nTextureWidth;         // +0x3b0 guess: name (client.dll:0xb84a29)
    int32_t m_nTextureHeight;        // +0x3b4 guess: name (client.dll:0xb84a21)
    uint8_t m_Opaque3B8[0x10];       // +0x3b8..+0x3c8 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_strPendingURL (+0x3c8)
    CUtlString m_strPendingURL;      // +0x3c8 guess: name
    CUtlString m_strPendingPostData; // +0x3d0 guess: name
    CUtlString m_strURL;             // +0x3d8 src: str "url" (client.dll:0xb7efc0)
    CUtlString m_strTitle;           // +0x3e0 guess: name (set with the HTMLTitle event, client.dll:0xb85d20)
    uint8_t m_Opaque3E8[4];          // +0x3e8..+0x3ec // RULE-EXCEPTION: filler-member, opaque CHTML state before m_flZoom (+0x3ec)
    float m_flZoom;                  // +0x3ec guess: name (client.dll:0xb7f21d)
    bool m_bHasKeyFocus;             // +0x3f0
    ScrollAnim_t m_ScrollVert;       // +0x3f8..+0x410
    ScrollAnim_t m_ScrollHoriz;      // +0x410..+0x428
    uint8_t m_Opaque428[4];          // +0x428..+0x42c // RULE-EXCEPTION: filler-member, opaque CHTML state before m_nMaxHorizScroll (+0x42c)
    int32_t m_nMaxHorizScroll;       // +0x42c guess: name (client.dll:0xb8065c)
    int32_t m_nContentWidth;         // +0x430
    int32_t m_nHorizScrollPos;       // +0x434 guess: name
    uint8_t m_Opaque438[0x08];       // +0x438..+0x440 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_nMaxVertScroll (+0x440)
    int32_t m_nMaxVertScroll;        // +0x440 guess: name (client.dll:0xb8063c)
    int32_t m_nContentHeight;        // +0x444
    int32_t m_nVertScrollPos;        // +0x448 guess: name
    uint8_t m_Opaque44C[4];          // +0x44c..+0x450 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_ZoomCurve (+0x450)
    CubicBezierPt_t m_ZoomCurve[4];  // +0x450..+0x470 guess: name (client.dll:0xb84f69..0xb84fa4)
    struct LinkAtPos_t {             // guess: names (public panorama html.h has the same members)
        CUtlString m_strURL;
        bool m_bLiveLink;
        bool m_bInput;               // +0x479; HTMLFormHasFocus is sent only when it is set (client.dll:0xb812e0)
    } m_LinkAtPos;                   // +0x470 (client.dll:0xb834b0)
    float m_flMouseX;                // +0x480 guess: name
    float m_flMouseY;                // +0x484 guess: name
    double m_flIgnoreInputUntil;     // +0x488
    double m_flAnalogZoomStartTime;  // +0x490 guess: name (client.dll:0xb84ec0)
    bool m_bShowPopup;               // +0x498 guess: name (client.dll:0xb84a75)
    bool m_bCanGoBack;               // +0x499 guess: name (HTML_CanGoBackAndForward_t::bCanGoBack, client.dll:0xb80c46)
    bool m_bCanGoForward;            // +0x49a guess: name (HTML_CanGoBackAndForward_t::bCanGoForward, client.dll:0xb80c58)
    int32_t m_nViewportWidth;        // +0x49c
    int32_t m_nViewportHeight;       // +0x4a0
    uint8_t m_Opaque4A4[0x04];       // +0x4a4..+0x4a8 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_pVertScrollBar (+0x4a8)
    CBaseScrollBar* m_pVertScrollBar;  // +0x4a8 guess: name (client.dll:0xb83100)
    CBaseScrollBar* m_pHorizScrollBar; // +0x4b0 guess: name (client.dll:0xb832ca)
    float m_flLastVertScrollPos;     // +0x4b8 guess: name (client.dll:0xb83252)
    float m_flLastHorizScrollPos;    // +0x4bc guess: name (client.dll:0xb83413)
    uint8_t m_Opaque4C0[0x04];       // +0x4c0..+0x4c4 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_bHasPaintedTexture (+0x4c4)
    bool m_bHasPaintedTexture;       // +0x4c4 guess: name
    uint8_t m_Opaque4C5[0x12];       // +0x4c5..+0x4d7 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_bMousePanning (+0x4d7)
    bool m_bMousePanning;            // +0x4d7
    float m_flPanStartX;             // +0x4d8 guess: name (client.dll:0xb83e8d)
    float m_flPanStartY;             // +0x4dc guess: name (client.dll:0xb83e96)
    CPanel2D* m_pMouseCursor;        // +0x4e0 guess: name (client.dll:0xb7c723)
    CubicBezierPt_t m_PanCurve[4];   // +0x4e8..+0x508 guess: name (client.dll:0xb83ef4..0xb83f30)
    bool m_bSecurityIsSecure;        // +0x508 guess: name
    bool m_bSecurityCertError;       // +0x509 guess: name
    bool m_bSecurityIsEVCert;        // +0x50a guess: name
    CUtlString m_strSecurityCertName;// +0x510 guess: name
    bool m_bScalePageToUI;           // +0x518 guess: name (the finished page gets the UI scale of the panel, client.dll:0xb8112b)
    bool m_bIgnoreLiveLinks;         // +0x519 guess: name (no link counts as live, client.dll:0xb834f0)
    uint8_t m_Opaque51A[0xe];        // +0x51a..+0x528 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_FormFocus (+0x528)
    HtmlFormHasFocus_t m_FormFocus;  // +0x528 guess: name
    bool m_bFormFocusSent;           // +0x558 guess: name
    bool m_bMouseDown;               // +0x559
    bool m_bZoomPending;             // +0x55a guess: name (client.dll:0xb7f1f6)
    uint8_t m_Opaque55B[0xd];        // +0x55b..+0x568 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_bKeyDown (+0x568)
    bool m_bKeyDown;                 // +0x568 guess: name (client.dll:0xb82723)
    uint32_t m_unBrowserHandle;      // +0x56c
    uint8_t m_Opaque570[0x30];       // +0x570..+0x5a0 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_pFileOpenDialog (+0x5a0)
    CPanelPtr<CFileOpenDialog> m_pFileOpenDialog;   // +0x5a0 guess: name
    CUtlVector<uint32_t> m_vecPendingDestroyBrowsers; // +0x5a8 guess: name
    int32_t m_nPopupX;               // +0x5c0 guess: name (client.dll:0xb84af5)
    int32_t m_nPopupY;               // +0x5c4 guess: name (client.dll:0xb84b00)
    int32_t m_nPopupWidth;           // +0x5c8 guess: name (client.dll:0xb84b3a)
    int32_t m_nPopupHeight;          // +0x5cc guess: name (client.dll:0xb84b32)
    int32_t m_nPopupTextureID;       // +0x5d0 guess: name (client.dll:0xb84abb)
    CUtlBuffer m_PopupImageBuffer;   // +0x5d8..+0x618 guess: name (client.dll:0xb84a8f..0xb84adf)
    uint8_t m_Opaque618[0xb8];       // +0x618..+0x6d0 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_bUseCustomWheel (+0x6d0)
    bool m_bUseCustomWheel;          // +0x6d0 src: str "manualscroll" (client.dll:0xb7c766)

    static IHTMLPanelOps* PanelOps(CPanel2D* pPanel) {
        return static_cast<IHTMLPanelOps*>(static_cast<void*>(pPanel->m_pPanel));
    }

    void OnFocusChanged();
    // Handler of the event HTMLFormFocusPending (registered at client.dll:0xb7b6cf). guess: name
    bool OnFormFocusPending(const CPanelPtr<IUIPanel>& hPanel); // client.dll:0xb812e0
    void OnContentSizeTraverse(float* pflWidth, float* pflHeight, float flMaxWidth, float flMaxHeight, bool bFinalDimensions) override; // slot 6: client.dll:0xb7fcd0
    void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override; // slot 7: client.dll:0xb82f30
    bool OnKeyDown(const KeyData_t& code) override; // slot 8: client.dll:0xb82710
    bool OnKeyUp(const KeyData_t& code) override; // slot 9: client.dll:0xb82e40
    void OnMouseMove(float flX, float flY) override; // slot 19: client.dll:0xb83d90
    void GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) override; // slot 69: client.dll:0xb7efc0

    // guess: names of the slots 79..89 (public panorama html.h has these notifications)
    virtual void OnURLChanged(const char* pchURL, const char* pchPostData, bool bIsRedirect); // slot 79 (+0x278) client.dll:0xb84600
    virtual void OnFinishRequest(const char* pchURL, const char* pchPageTitle);               // slot 80 (+0x280) empty
    virtual void v81();                                                                       // slot 81: client.dll:0xb84250
    virtual bool OnStartRequest(const char* pchURL, const char* pchTarget, const char* pchPostData, bool bIsRedirect); // slot 82 (+0x290) client.dll:0xb84420; the four fields of HTML_StartRequest_t, client.dll:0xb81f86
    virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86();
    virtual void OnSetHTMLTitle(const char* pchTitle);                                        // slot 87 (+0x2b8) client.dll:0xb85d20
    virtual void v88();
    virtual void OnSetStatusText(const char* pchText);                                        // slot 89 (+0x2c8) client.dll:0xb84280

    // Results of the browser surface (STEAM_CALLBACK / STEAM_CALLRESULT members)
    void OnBrowserReady(HTML_BrowserReady_t* pParam, bool bIOFailure); // client.dll:0xb7fb30
    void OnCanGoBackAndForward(HTML_CanGoBackAndForward_t* pParam);    // client.dll:0xb80c20
    void OnCloseBrowser(HTML_CloseBrowser_t* pParam);                  // client.dll:0xb80d60
    void OnFileOpenDialog(HTML_FileOpenDialog_t* pParam);              // client.dll:0xb80fe0
    void OnFinishedRequest(HTML_FinishedRequest_t* pParam);            // client.dll:0xb81110
    void OnJSAlert(HTML_JSAlert_t* pParam);                            // client.dll:0xb81430
    void OnJSConfirm(HTML_JSConfirm_t* pParam);                        // client.dll:0xb81590
    void OnOpenLinkInNewTab(HTML_OpenLinkInNewTab_t* pParam);          // client.dll:0xb81b00
    void OnBrowserStartRequest(HTML_StartRequest_t* pParam);           // client.dll:0xb81f30 guess: name
    void OnLinkAtPosition(HTML_LinkAtPosition_t* pParam);              // client.dll:0xb834b0
    void OnBrowserURLChanged(HTML_URLChanged_t* pParam);               // client.dll:0xb821f0 guess: name

    void AdjustZoom(float flDelta, bool bCenter);                      // client.dll:0xb7f1f0
    bool HandleHTMLGamePadAnalog(const GamePadData_t& code, bool* pbResult); // client.dll:0xb80360 guess: name
    void SendMouseMove(float flX, float flY);                          // client.dll:0xb80ed0 guess: name
    void AnalogMoveCursor(float flX, float flY, float flDeadZone);     // client.dll:0xb84e50 guess: name
    void ScrollBy(bool bHorizontal, float flDelta, float flScale, bool bFast, void* pUnused); // client.dll:0xb85570 guess: name
    void OpenURL(const char* pchURL);                                  // client.dll:0xb84630
    void OpenURLWithPostData(const char* pchURL, const char* pchPostData); // client.dll:0xb84bc0 guess: name
    void UpdateLinkAtPosition();                                       // client.dll:0xb853e0 guess: name
    void UpdateBrowserSize();                                          // client.dll:0xb85480 guess: name
    void SetBrowserSize(int32_t nWidth, int32_t nHeight);              // client.dll:0xb85a90 guess: name
    void UpdateScrollBar(bool bHorizontal, float flFinalSize);         // client.dll:0xb85f00 guess: name
};
static_assert(offsetof(CHTML, m_bBrowserReady) == 0x391, "CHTML::m_bBrowserReady");
static_assert(offsetof(CHTML, m_strURL) == 0x3d8, "CHTML::m_strURL");
static_assert(offsetof(CHTML, m_flZoom) == 0x3ec, "CHTML::m_flZoom");
static_assert(offsetof(CHTML, m_bHasKeyFocus) == 0x3f0, "CHTML::m_bHasKeyFocus");
static_assert(offsetof(CHTML, m_ScrollVert) == 0x3f8, "CHTML::m_ScrollVert");
static_assert(offsetof(CHTML, m_ScrollHoriz) == 0x410, "CHTML::m_ScrollHoriz");
static_assert(offsetof(CHTML, m_LinkAtPos) == 0x470, "CHTML::m_LinkAtPos");
static_assert(offsetof(CHTML, m_bCanGoBack) == 0x499, "CHTML::m_bCanGoBack");
static_assert(offsetof(CHTML, m_bCanGoForward) == 0x49a, "CHTML::m_bCanGoForward");
static_assert(offsetof(CHTML, m_nViewportWidth) == 0x49c, "CHTML::m_nViewportWidth");
static_assert(offsetof(CHTML, m_bScalePageToUI) == 0x518, "CHTML::m_bScalePageToUI");
static_assert(offsetof(CHTML, m_bZoomPending) == 0x55a, "CHTML::m_bZoomPending");
static_assert(offsetof(CHTML, m_unBrowserHandle) == 0x56c, "CHTML::m_unBrowserHandle");
static_assert(offsetof(CHTML, m_pFileOpenDialog) == 0x5a0, "CHTML::m_pFileOpenDialog");
static_assert(offsetof(CHTML, m_vecPendingDestroyBrowsers) == 0x5a8, "CHTML::m_vecPendingDestroyBrowsers");
static_assert(offsetof(CHTML, m_nPopupX) == 0x5c0, "CHTML::m_nPopupX");
static_assert(offsetof(CHTML, m_PopupImageBuffer) == 0x5d8, "CHTML::m_PopupImageBuffer");
static_assert(offsetof(CHTML, m_bUseCustomWheel) == 0x6d0, "CHTML::m_bUseCustomWheel");

} // namespace panorama

// src: RTTI (.?AVCTexturePanel@@ in client.dll, vtable client.dll:0xcd5168; child texture panel owned by panorama::CHTML)
class CTexturePanel : public panorama::CPanel2D {
public:
    virtual void Paint() override; // slot 3; src: client.dll:0xb848f0

    panorama::CHTML* m_pParentHTML; // +0x20 guess: name (client.dll:0xb84902)
};
static_assert(offsetof(CTexturePanel, m_pParentHTML) == 0x20, "CTexturePanel::m_pParentHTML");
