// src: str "CGrid::EventInputFocusSet" @ 0xcd8b68 (client.dll:0xb9b990, 767 B)
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)
#include <stddef.h>
#include <stdint.h>

class CVProfile {
public:
    __declspec(dllimport) void EnterScope(const char* pszName, int budgetGroupID, const char* pszGroup, bool bDetail, int budgetFlags);
    __declspec(dllimport) void ExitScope();

    uint8_t m_OpaqueVProfHead[0x1020]; // +0x00..+0x1020 // RULE-EXCEPTION: filler-member, opaque CVProfile prefix before m_nEnabled (+0x1020)
    int32_t m_nEnabled;                // +0x1020
};
static_assert(offsetof(CVProfile, m_nEnabled) == 0x1020, "CVProfile::m_nEnabled");

extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile; // src: tier0.dll!g_VProfCurrentProfile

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

extern CPanelHandle g_InvalidPanelHandle; // src: client.dll:0x1052a50

namespace panorama {

class IUIPanelClient;
class CPanel2D;

struct IUIPanel {
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
    virtual void v020(); virtual void v028(); virtual void v030();
    virtual IUIPanelClient* ClientPtr(); // +0x38
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
    virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0();
    virtual IUIPanel* GetParent(); // +0xd8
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
    virtual void v460(); virtual void v468(); virtual void v470(); virtual void v478();
    virtual void v480(); virtual void v488(); virtual void v490(); virtual void v498();
    virtual void v4a0(); virtual void v4a8(); virtual void v4b0(); virtual void v4b8();
    virtual void v4c0(); virtual void v4c8(); virtual void v4d0(); virtual void v4d8();
    virtual void v4e0(); virtual void v4e8(); virtual void v4f0(); virtual void v4f8();
    virtual void v500(); virtual void v508(); virtual void v510(); virtual void v518();
    virtual void v520(); virtual void v528(); virtual void v530(); virtual void v538();
    virtual void v540(); virtual void v548(); virtual void v550(); virtual void v558();
    virtual void v560(); virtual void v568(); virtual void v570(); virtual void v578();
    virtual void v580(); virtual void v588(); virtual void v590(); virtual void v598();
    virtual void v5a0(); virtual void v5a8(); virtual void v5b0();
    virtual void SetFocus(); // +0x5b8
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
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual IUIPanel* GetPanelFromHandle(const CPanelHandle& hPanel); // +0x118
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

struct EmptyEventTag_t {};

void DispatchFocusEvent(EmptyEventTag_t tag, CPanel2D* pPanel, bool bFlag); // src: client.dll:0xb991b0

template <typename T>
class CPanelPtr {
public:
    mutable CPanelHandle m_Handle;

    void Set(T* pPanel); // src: client.dll:0x0e86e0
    T* GetOutOfLine();   // src: client.dll:0x0b91c0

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

    T* operator->() const {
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

struct CScopedVProf {
    int32_t m_nEnabled;
    CScopedVProf(const char* pszName) {
        m_nEnabled = g_VProfCurrentProfile.m_nEnabled;
        if (m_nEnabled) {
            g_VProfCurrentProfile.EnterScope(pszName, 0, "PanoramaUI", false, 4);
        }
    }
    ~CScopedVProf() {
        if (m_nEnabled) {
            g_VProfCurrentProfile.ExitScope();
        }
    }
};

class CGrid : public CPanel2D {
public:
    uint64_t m_unk20;
    uint64_t m_unk28;
    CPanelPtr<CPanel2D> m_hFocusedChild; // +0x30
    uint64_t m_unk38;
    uint64_t m_unk40; uint64_t m_unk48;
    uint64_t m_unk50; uint64_t m_unk58;
    uint64_t m_unk60; uint64_t m_unk68;
    uint64_t m_unk70; uint64_t m_unk78;
    uint64_t m_unk80; uint64_t m_unk88;
    uint16_t m_unk90;
    bool m_bLayoutDirty;                 // +0x92
    uint8_t m_unk93;
    uint32_t m_unk94;
    double m_dLastFocusTime;             // +0x98
    uint64_t m_unkA0; uint64_t m_unkA8;
    uint64_t m_unkB0;
    int32_t m_nVisibleChildCount;        // +0xb8

    void UpdateLayout();                      // src: client.dll:0xba1da0
    void SetFocusedChild(CPanel2D* pChild);   // src: client.dll:0xb9fdc0
    int GetVisibleChildCount2();              // src: client.dll:0xb9c9d0
    CPanel2D* GetVisibleChild(int iIndex);    // src: client.dll:0xb9c920

    int GetVisibleChildCount() {
        int32_t nEnabled = g_VProfCurrentProfile.m_nEnabled;
        if (nEnabled) {
            g_VProfCurrentProfile.EnterScope("CGrid::GetVisibleChildCount", 0, "PanoramaUI", false, 4);
        }
        if (m_bLayoutDirty) {
            UpdateLayout();
        }
        int32_t nCount = m_nVisibleChildCount;
        if (nEnabled) {
            g_VProfCurrentProfile.ExitScope();
        }
        return nCount;
    }

    // src: str "CGrid::EventInputFocusSet" @ 0xcd8b68 (client.dll:0xb9b990)
    bool EventInputFocusSet(const CPanelPtr<CPanel2D>& hPanel);
};

bool CGrid::EventInputFocusSet(const CPanelPtr<CPanel2D>& hPanel) {
    int32_t nEnabled = g_VProfCurrentProfile.m_nEnabled;
    if (nEnabled) {
        g_VProfCurrentProfile.EnterScope("CGrid::EventInputFocusSet", 0, "PanoramaUI", false, 4);
    }
    if (GetVisibleChildCount() != 0) {
        m_dLastFocusTime = g_pUIEngine->GetCurrentTime();
        if (hPanel.GetPanel()) {
            IUIPanel* pParent = hPanel.GetPanel()->GetParent();
            CPanel2D* pParentClient = pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr;
            if (pParentClient == this) {
                SetFocusedChild(hPanel.Get());
            } else if (hPanel.Get() == this) {
                if (GetVisibleChildCount2()) {
                    m_hFocusedChild.Set(GetVisibleChild(0));
                    if (m_hFocusedChild.GetOutOfLine()) {
                        m_hFocusedChild->m_pPanel->SetFocus();
                        EmptyEventTag_t tag;
                        DispatchFocusEvent(tag, this, false);
                    }
                }
            }
        }
    }
    if (nEnabled) {
        g_VProfCurrentProfile.ExitScope();
    }
    return false;
}

} // namespace panorama
