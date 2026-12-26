#pragma once
// src: RTTI (.?AVCHTML@panorama@@, .?AVCPanel2D@panorama@@, .?AVIHTMLResponses@panorama@@ in client.dll)
// Canonical Source 2 panorama::CHTML header
// (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"
#include "tier1/utlstring.h"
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
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void KeyUp(uint32_t unBrowserHandle, uint32_t nNativeKeyCode, uint32_t eHTMLKeyModifiers); // slot 19 (+0x98): client.dll:0xb82ef1 (ISteamHTMLSurface order)
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void SetKeyFocus(uint32_t unBrowserHandle, bool bHasFocus); // slot 23 (+0xb8)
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

// Results of the browser. src: public Steamworks SDK isteamhtmlsurface.h; the offsets are read in client.dll:0xb81110..0xb82402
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

extern IHTMLUIEngine* g_pHTMLUIEngine; // src: client.dll:0x1121670

class CHTML : public CPanel2D, public IHTMLResponses {
public:
    uint8_t m_Opaque28[0x3b0];  // +0x028..+0x3d8 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_strURL (+0x3d8)
    CUtlString m_strURL;        // +0x3d8 src: str "url" (client.dll:0xb7efc0)
    CUtlString m_strTitle;      // +0x3e0 guess: name (set with the HTMLTitle event, client.dll:0xb85d20)
    uint8_t m_Opaque3E8[8];     // +0x3e8..+0x3f0 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_bHasKeyFocus (+0x3f0)
    bool m_bHasKeyFocus;        // +0x3f0
    uint8_t m_Opaque3F1[0x7f];  // +0x3f1..+0x470 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_LinkAtPos (+0x470)
    struct LinkAtPos_t {        // guess: names (public panorama html.h has the same members)
        CUtlString m_strURL;
        bool m_bLiveLink;
        bool m_bInput;          // +0x479; HTMLFormHasFocus is sent only when it is set (client.dll:0xb812e0)
    } m_LinkAtPos;              // +0x470 (client.dll:0xb834b0)
    uint8_t m_Opaque480[0x98];  // +0x480..+0x518 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_bScalePageToUI (+0x518)
    bool m_bScalePageToUI;      // +0x518 guess: name (the finished page gets the UI scale of the panel, client.dll:0xb8112b)
    bool m_bIgnoreLiveLinks;    // +0x519 guess: name (no link counts as live, client.dll:0xb834f0)
    uint8_t m_Opaque51A[0xe];   // +0x51a..+0x528 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_FormFocus (+0x528)
    HtmlFormHasFocus_t m_FormFocus; // +0x528 guess: name
    bool m_bFormFocusSent;      // +0x558 guess: name
    uint8_t m_Opaque559[0x13];  // +0x559..+0x56c // RULE-EXCEPTION: filler-member, opaque CHTML state before m_unBrowserHandle (+0x56c)
    uint32_t m_unBrowserHandle; // +0x56c

    static IHTMLPanelOps* PanelOps(CPanel2D* pPanel) {
        return static_cast<IHTMLPanelOps*>(static_cast<void*>(pPanel->m_pPanel));
    }

    void OnFocusChanged();
    // Handler of the event HTMLFormFocusPending (registered at client.dll:0xb7b6cf). guess: name
    bool OnFormFocusPending(const CPanelPtr<IUIPanel>& hPanel); // client.dll:0xb812e0
    bool OnKeyUp(const KeyData_t& code) override; // slot 9: client.dll:0xb82e40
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

    // Results of the browser surface (STEAM_CALLBACK members)
    void OnFinishedRequest(HTML_FinishedRequest_t* pParam);    // client.dll:0xb81110
    void OnJSAlert(HTML_JSAlert_t* pParam);                    // client.dll:0xb81430
    void OnJSConfirm(HTML_JSConfirm_t* pParam);                // client.dll:0xb81590
    void OnOpenLinkInNewTab(HTML_OpenLinkInNewTab_t* pParam);  // client.dll:0xb81b00
    void OnLinkAtPosition(HTML_LinkAtPosition_t* pParam);      // client.dll:0xb834b0
    void OnBrowserURLChanged(HTML_URLChanged_t* pParam);       // client.dll:0xb821f0 guess: name
};
static_assert(offsetof(CHTML, m_bHasKeyFocus) == 0x3f0, "CHTML::m_bHasKeyFocus");
static_assert(offsetof(CHTML, m_bScalePageToUI) == 0x518, "CHTML::m_bScalePageToUI");
static_assert(offsetof(CHTML, m_unBrowserHandle) == 0x56c, "CHTML::m_unBrowserHandle");

} // namespace panorama
