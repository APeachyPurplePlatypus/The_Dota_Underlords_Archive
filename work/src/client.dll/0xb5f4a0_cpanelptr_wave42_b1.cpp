// src: client.dll:0xb5f4a0, 0xb58a10, 0xb64a20, 0xbb9ac0, 0xbbc590, 0xbbc6a0 (panorama CPanelPtr<T> wave 42 batch 1)
#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 4)
struct CPanelHandle {
    union {
        uint64_t m_Value;
        struct {
            uint32_t m_nIndex;
            uint32_t m_nSerial;
        };
    };
    CPanelHandle() : m_Value(0) {}
    bool operator==(const CPanelHandle& rhs) const {
        return m_nIndex == rhs.m_nIndex && m_nSerial == rhs.m_nSerial;
    }
    bool operator!=(const CPanelHandle& rhs) const {
        return !(*this == rhs);
    }
    CPanelHandle& operator=(const CPanelHandle& rhs) {
        m_Value = rhs.m_Value;
        return *this;
    }
};
#pragma pack(pop)

struct PanelEventType_t {
    uint16_t m_nEventID;
};

struct PanelPayload_t {
    uint32_t m_nVal0;
    uint32_t m_nVal1;
    uint32_t m_nVal2;
    uint32_t m_nVal3;
    uint32_t m_nVal4;
    uint32_t m_nVal5;
    uint32_t m_nVal6;
    uint32_t m_nVal7;
    uint32_t m_nVal8;
    uint32_t m_nVal9;
    uint32_t m_nValA;
};

extern CPanelHandle g_InvalidPanelHandle;    // src: client.dll:0x1052a50
extern const char* g_pszDropDownClass;       // src: client.dll:0x104cdf8
extern const char* g_pszLangClass;           // src: client.dll:0x104de10
extern uint8_t g_bLangToggleState;           // src: client.dll:0x11228c5
extern PanelEventType_t g_PanelEventType;    // src: client.dll:0x104dce8

namespace panorama {

class CPanel2D;
class IUIPanelClient;
class CPanelEventBase;

struct IUIPanel {
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
    virtual void v020(); virtual void v028(); virtual void v030();
    virtual IUIPanelClient* ClientPtr(); // +0x38
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
    virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
    virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218();
    virtual void v220(); virtual void v228(); virtual void v230(); virtual void v238();
    virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258();
    virtual void v260(); virtual void v268(); virtual void v270(); virtual void v278();
    virtual void v280(); virtual void v288(); virtual void v290(); virtual void v298();
    virtual void v2a0(); virtual void v2a8(); virtual void v2b0(); virtual void v2b8();
    virtual void v2c0(); virtual void v2c8(); virtual void v2d0(); virtual void v2d8();
    virtual void v2e0(); virtual void v2e8(); virtual void v2f0(); virtual void v2f8();
    virtual void v300(); virtual void v308(); virtual void v310(); virtual void v318();
    virtual void v320(); virtual void v328(); virtual void v330(); virtual void v338();
    virtual void v340(); virtual void v348(); virtual void v350(); virtual void v358();
    virtual void v360(); virtual void v368(); virtual void v370(); virtual void v378();
    virtual void v380(); virtual void v388(); virtual void v390(); virtual void v398();
    virtual void v3a0(); virtual void v3a8(); virtual void v3b0(); virtual void v3b8();
    virtual void v3c0(); virtual void v3c8(); virtual void v3d0(); virtual void v3d8();
    virtual void v3e0(); virtual void v3e8(); virtual void v3f0(); virtual void v3f8();
    virtual void v400(); virtual void v408(); virtual void v410(); virtual void v418();
    virtual void v420(); virtual void v428(); virtual void v430(); virtual void v438();
    virtual void v440(); virtual void v448(); virtual void v450(); virtual void v458();
    virtual void RemoveClass(const char* pszClass); // +0x460
    virtual void v468(); virtual void v470(); virtual void v478();
    virtual void v480(); virtual void v488(); virtual void v490(); virtual void v498();
    virtual void v4a0(); virtual void v4a8();
    virtual bool BHasClass(const char* pszClass); // +0x4b0
    virtual void v4b8();
    virtual void v4c0(); virtual void v4c8(); virtual void v4d0(); virtual void v4d8();
    virtual void v4e0(); virtual void v4e8(); virtual void v4f0(); virtual void v4f8();
    virtual void v500(); virtual void v508(); virtual void v510(); virtual void v518();
    virtual void v520(); virtual void v528(); virtual void v530(); virtual void v538();
    virtual void v540(); virtual void v548(); virtual void v550(); virtual void v558();
    virtual void v560(); virtual void v568(); virtual void v570(); virtual void v578();
    virtual void v580(); virtual void v588(); virtual void v590(); virtual void v598();
    virtual void v5a0(); virtual void v5a8(); virtual void v5b0(); virtual void v5b8();
    virtual void v5c0(); virtual void v5c8(); virtual void v5d0(); virtual void v5d8();
    virtual void v5e0(); virtual void v5e8(); virtual void v5f0(); virtual void v5f8();
    virtual void v600(); virtual void v608(); virtual void v610(); virtual void v618();
    virtual void v620(); virtual void v628(); virtual void v630(); virtual void v638();
    virtual void v640(); virtual void v648(); virtual void v650(); virtual void v658();
    virtual void v660(); virtual void v668(); virtual void v670(); virtual void v678();
    virtual void v680(); virtual void v688(); virtual void v690(); virtual void v698();
    virtual void v6a0(); virtual void v6a8(); virtual void v6b0(); virtual void v6b8();
    virtual void v6c0(); virtual void v6c8(); virtual void v6d0(); virtual void v6d8();
    virtual void v6e0(); virtual void v6e8(); virtual void v6f0(); virtual void v6f8();
    virtual void v700(); virtual void v708(); virtual void v710(); virtual void v718();
    virtual void v720(); virtual void v728(); virtual void v730(); virtual void v738();
    virtual void v740(); virtual void v748(); virtual void v750(); virtual void v758();
    virtual void v760(); virtual void v768(); virtual void v770(); virtual void v778();
    virtual void v780(); virtual void v788(); virtual void v790(); virtual void v798();
    virtual void v7a0(); virtual void v7a8(); virtual void v7b0(); virtual void v7b8();
    virtual void v7c0(); virtual void v7c8(); virtual void v7d0(); virtual void v7d8();
    virtual void v7e0(); virtual void v7e8(); virtual void v7f0(); virtual void v7f8();
    virtual void v800(); virtual void v808(); virtual void v810(); virtual void v818();
    virtual void v820(); virtual void v828(); virtual void v830(); virtual void v838();
    virtual void v840(); virtual void v848(); virtual void v850(); virtual void v858();
    virtual void v860(); virtual void v868(); virtual void v870(); virtual void v878();
    virtual void v880(); virtual void v888(); virtual void v890(); virtual void v898();
    virtual void v8a0(); virtual void v8a8();
    virtual bool VFunc_8b0(); // +0x8b0
};

struct IUIEngine {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual double GetCurrentTime(); // +0x50
    virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21();
    virtual CPanelHandle GetPanelHandle(const IUIPanel* pPanel);      // +0x110
    virtual IUIPanel* GetPanelFromHandle(const CPanelHandle& hPanel); // +0x118
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31();
    virtual void DispatchEvent(CPanelEventBase* pEvent);              // +0x190
    virtual void v33();
    virtual bool IsEventRegistered(const PanelEventType_t& type);     // +0x1a0
    virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
    virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v4a(); virtual void v4b();
    virtual void v4c(); virtual void v4d(); virtual void v4e(); virtual void v4f();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57();
    virtual void v58(); virtual void v59(); virtual void v5a(); virtual void v5b();
    virtual void v5c(); virtual void v5d(); virtual void v5e(); virtual void v5f();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v6a(); virtual void v6b();
    virtual void v6c(); virtual void v6d(); virtual void v6e(); virtual void v6f();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73();
    virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77();
    virtual void v78(); virtual void v79(); virtual void v7a(); virtual void v7b();
    virtual void v7c(); virtual void v7d(); virtual void v7e(); virtual void v7f();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89();
    virtual void* ResolvePanelData(IUIPanel* pPanel, uint64_t val, uint64_t* pVal); // +0x450
};

} // namespace panorama

extern panorama::IUIEngine* g_pUIEngine; // src: client.dll:0x1121670

namespace panorama {

class IUIPanelClient {
public:
    virtual IUIPanel* GetPanel(); // +0x00
    IUIPanel* m_pPanel;           // +0x08
};

class CPanel2D : public IUIPanelClient {
public:
    uint64_t m_unk10; // +0x10
    uint64_t m_unk18; // +0x18
};

class CLabel : public CPanel2D {
public:
    virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void vA0(); virtual void vA8(); virtual void vB0(); virtual void vB8();
    virtual void vC0(); virtual void vC8(); virtual void vD0(); virtual void vD8();
    virtual void vE0(); virtual void vE8(); virtual void vF0(); virtual void vF8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1A0(); virtual void v1A8(); virtual void v1B0(); virtual void v1B8();
    virtual void v1C0(); virtual void v1C8(); virtual void v1D0(); virtual void v1D8();
    virtual void v1E0(); virtual void v1E8(); virtual void v1F0(); virtual void v1F8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218();
    virtual void v220(); virtual void v228(); virtual void v230(); virtual void v238();
    virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258();
    virtual void v260(); virtual void v268(); virtual void v270();
    virtual void SetText(const char* pszText, int nFlags); // +0x278
};

template <typename T>
class CPanelPtr {
public:
    mutable CPanelHandle m_Handle;

    IUIPanel* GetPanel() const {
        if (m_Handle != g_InvalidPanelHandle && g_pUIEngine) {
            IUIPanel* pPanel = g_pUIEngine->GetPanelFromHandle(m_Handle);
            if (!pPanel) {
                m_Handle = g_InvalidPanelHandle;
                return nullptr;
            }
            return pPanel;
        }
        return nullptr;
    }

    T* Get() const {
        if (m_Handle != g_InvalidPanelHandle && g_pUIEngine) {
            IUIPanel* pPanel = g_pUIEngine->GetPanelFromHandle(m_Handle);
            if (!pPanel) {
                m_Handle = g_InvalidPanelHandle;
                return nullptr;
            }
            return static_cast<T*>(pPanel->ClientPtr());
        }
        return nullptr;
    }

    T* Get() {
        if (m_Handle != g_InvalidPanelHandle && g_pUIEngine) {
            IUIPanel* pPanel = g_pUIEngine->GetPanelFromHandle(m_Handle);
            if (pPanel) {
                return static_cast<T*>(pPanel->ClientPtr());
            }
            m_Handle = g_InvalidPanelHandle;
        }
        return nullptr;
    }
};

struct EmptyEventTag_t {};

void DispatchDropDownEvent(EmptyEventTag_t tag, CPanel2D* pMenu, bool bShow, CPanel2D* pTarget); // src: client.dll:0xb5db90

class CDropDownFocus : public CPanel2D {
public:
    CPanel2D* m_pMenu; // +0x20

    // src: guess - removes dropdown class and dispatches close event when another panel gains focus (client.dll:0xb5f4a0)
    bool OnFocusChanged(const CPanelPtr<CPanel2D>& hPanel);
};

bool CDropDownFocus::OnFocusChanged(const CPanelPtr<CPanel2D>& hPanel) {
    if (hPanel.GetPanel() != this->GetPanel()) {
        if (m_pPanel->BHasClass(g_pszDropDownClass)) {
            m_pPanel->RemoveClass(g_pszDropDownClass);
            EmptyEventTag_t tag;
            DispatchDropDownEvent(tag, m_pMenu, false, m_pMenu);
        }
    }
    return false;
}

class CLanguageMenu : public CPanel2D {
public:
    uint64_t m_unk20; uint64_t m_unk28; uint64_t m_unk30; uint64_t m_unk38;
    uint64_t m_unk40; uint64_t m_unk48; uint64_t m_unk50; uint64_t m_unk58;
    uint64_t m_unk60; uint64_t m_unk68; uint64_t m_unk70; uint64_t m_unk78;
    uint64_t m_unk80; uint64_t m_unk88; uint64_t m_unk90; uint64_t m_unk98;
    uint64_t m_unkA0;
    CLabel* m_pLabel;    // +0xa8

    // src: guess - updates language label when matching panel receives expected toggle state (client.dll:0xbbc6a0)
    bool OnPanelStateEvent(const CPanelPtr<CPanel2D>& hPanel, const uint8_t* pState);
};

bool CLanguageMenu::OnPanelStateEvent(const CPanelPtr<CPanel2D>& hPanel, const uint8_t* pState) {
    if (!m_pLabel)
        return false;
    if (hPanel.Get() == m_pLabel && *pState == g_bLangToggleState) {
        if (m_pLabel->m_pPanel->BHasClass(g_pszLangClass)) {
            m_pLabel->SetText("#UI_Languages", 0);
            m_pLabel->m_pPanel->RemoveClass(g_pszLangClass);
        }
    }
    return true;
}

class CInteractivePanel : public CPanel2D {
public:
    uint64_t m_unk20; uint64_t m_unk28; uint64_t m_unk30; uint64_t m_unk38;
    uint64_t m_unk40; uint64_t m_unk48; uint64_t m_unk50; uint64_t m_unk58;
    uint64_t m_unk60; uint64_t m_unk68; uint64_t m_unk70; uint64_t m_unk78;
    uint64_t m_unk80; uint64_t m_unk88; uint64_t m_unk90; uint64_t m_unk98;
    uint64_t m_unkA0; uint64_t m_unkA8; uint64_t m_unkB0; uint64_t m_unkB8;
    uint32_t m_unkC0;    // +0xc0
    int32_t m_nMode;     // +0xc4
    bool m_bBlocked;     // +0xc8

    bool CheckModeCondition();          // src: client.dll:0xb561d0
    void ApplyModeStateA(bool bEnable); // src: client.dll:0xb58560
    void ApplyModeStateB(bool bEnable); // src: client.dll:0xb587c0
    void HandleDefaultMode();           // src: client.dll:0xb5ce90

    // src: guess - handles panel activation event based on current mode (client.dll:0xb58a10)
    bool OnPanelActivate(const CPanelPtr<CPanel2D>& hPanel, uint8_t nCode);
};

bool CInteractivePanel::OnPanelActivate(const CPanelPtr<CPanel2D>& hPanel, uint8_t nCode) {
    if (hPanel.Get() == this && !m_pPanel->VFunc_8b0()) {
        if (m_nMode == 2) {
            bool bEnable = !CheckModeCondition() || nCode != 3;
            ApplyModeStateA(bEnable);
            ApplyModeStateB(bEnable);
            return true;
        }
        if (!m_bBlocked) {
            HandleDefaultMode();
            return true;
        }
    }
    return false;
}

class CContextMenuHost : public CPanel2D {
public:
    CPanelPtr<CPanel2D> m_hTarget; // +0x20

    void FinishContextMenu(void* pOut, void* pResolved); // src: client.dll:0xb64b30

    // src: guess - resolves target panel data and opens context menu body (client.dll:0xb64a20)
    void OpenContextMenu(void* pOut, uint64_t nArg);
};

void CContextMenuHost::OpenContextMenu(void* pOut, uint64_t nArg) {
    IUIPanel* pPanel = m_hTarget.Get() ? m_hTarget.Get()->GetPanel() : this->GetPanel();
    void* pResolved = g_pUIEngine->ResolvePanelData(pPanel, nArg, &nArg);
    FinishContextMenu(pOut, pResolved);
}

struct CSubTimer {
    void SetProgress(float flVal); // src: client.dll:0xb63b30
    void Reset();                  // src: client.dll:0xb63aa0
};

class CTimerPanel : public CPanel2D {
public:
    uint64_t m_unk20; uint64_t m_unk28; uint64_t m_unk30; uint64_t m_unk38;
    uint64_t m_unk40; uint64_t m_unk48; uint64_t m_unk50; uint64_t m_unk58;
    uint64_t m_unk60; uint64_t m_unk68; uint64_t m_unk70; uint64_t m_unk78;
    uint64_t m_unk80; uint64_t m_unk88; uint64_t m_unk90; uint64_t m_unk98;
    uint64_t m_unkA0; uint64_t m_unkA8; uint64_t m_unkB0; uint64_t m_unkB8;
    uint64_t m_unkC0; uint64_t m_unkC8; uint64_t m_unkD0; uint64_t m_unkD8;
    uint64_t m_unkE0; uint64_t m_unkE8; uint64_t m_unkF0;
    double m_dStartTime; // +0xf8
    double m_dEndTime;   // +0x100
    int32_t m_nState;    // +0x108
    int32_t m_nSubState; // +0x10c
    CSubTimer m_Timer;   // +0x110

    void NotifyTimerState(int nState); // src: client.dll:0xbb3990

    void SetStateAndUpdate(int32_t nState) {
        m_nState = nState;
        double dNow = g_pUIEngine->GetCurrentTime();
        m_dStartTime = dNow;
        m_dEndTime = dNow + static_cast<double>(0.35f);
        m_nSubState = 0;
        if (m_nState != 0) {
            m_Timer.SetProgress(0.0f);
        } else {
            m_Timer.Reset();
        }
    }

    // src: guess - resets active panel timer and notifies listeners on matching panel event (client.dll:0xbbc590)
    bool OnTimerCancel(const CPanelPtr<CPanel2D>& hPanel);
};

bool CTimerPanel::OnTimerCancel(const CPanelPtr<CPanel2D>& hPanel) {
    if (this->GetPanel() == hPanel.GetPanel()) {
        if (m_nState != 0) {
            SetStateAndUpdate(0);
        }
        NotifyTimerState(0);
        return true;
    }
    return false;
}

class CPanelEventBase {
public:
    virtual ~CPanelEventBase() {}
    PanelEventType_t m_Type; // +0x08
    CPanelHandle m_hPanel;   // +0x0c

    CPanelEventBase(PanelEventType_t type, IUIPanel* pPanel)
        : m_Type(type), m_hPanel(g_InvalidPanelHandle) {
        if (pPanel) {
            m_hPanel = g_pUIEngine->GetPanelHandle(pPanel);
        } else {
            m_hPanel = g_InvalidPanelHandle;
        }
    }
};

class CPayloadPanelEvent : public CPanelEventBase {
public:
    PanelPayload_t m_Payload; // +0x18

    CPayloadPanelEvent(PanelEventType_t type, IUIPanel* pPanel, const PanelPayload_t& payload)
        : CPanelEventBase(type, pPanel), m_Payload(payload) {}
};

// src: guess - allocates and dispatches a panel payload event if registered (client.dll:0xbb9ac0)
void DispatchPayloadPanelEvent(void* /*pUnused*/, CPanel2D* pPanel, const PanelPayload_t& payload) {
    if (!g_pUIEngine->IsEventRegistered(g_PanelEventType))
        return;
    IUIEngine* pEngine = g_pUIEngine;
    pEngine->DispatchEvent(new CPayloadPanelEvent(
        g_PanelEventType,
        pPanel ? pPanel->GetPanel() : nullptr,
        payload
    ));
}

} // namespace panorama
