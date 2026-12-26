// src: RTTI (.?AVCDAC_UI_ContextMenu_Party@@, .?AVCUI_ContextMenu_Base@@) + str "PartyContextMenu"
// client.dll:0x11aaa0 (339 B) - ShowPartyContextMenu (creates CDAC_UI_ContextMenu_Party)
#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void v0();
    virtual void* Alloc(size_t nSize);
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

struct CPanelHandle {
    uint32_t m_nIndex;
    uint32_t m_nSerial;

    bool operator!=(const CPanelHandle& other) const {
        return m_nIndex != other.m_nIndex || m_nSerial != other.m_nSerial;
    }
};
extern const CPanelHandle g_InvalidPanelHandle; // client.dll:0x1052a50

class CPanel2D;
class CUIPanel;

class CUIPanel {
public:
    virtual void S000(); virtual void S001(); virtual void S002(); virtual void S003(); virtual void S004();
    virtual void S005(); virtual void S006();
    virtual CPanel2D* GetClientPanel(); // +0x38
    virtual void S008(); virtual void S009(); virtual void S010(); virtual void S011();
    virtual void LoadLayout(const char* pszPath, int nFlags, int nParam); // +0x60
    virtual void S013(); virtual void S014(); virtual void S015(); virtual void S016(); virtual void S017();
    virtual void S018(); virtual void S019(); virtual void S020(); virtual void S021(); virtual void S022();
    virtual void S023(); virtual void S024(); virtual void S025(); virtual void S026(); virtual void S027();
    virtual void S028();
    virtual void SetVisible(bool bVisible); // +0xe8
    virtual void S030(); virtual void S031(); virtual void S032(); virtual void S033(); virtual void S034();
    virtual void S035(); virtual void S036(); virtual void S037(); virtual void S038(); virtual void S039();
    virtual void S040(); virtual void S041(); virtual void S042(); virtual void S043(); virtual void S044();
    virtual void S045(); virtual void S046();
    virtual CUIPanel* FindChildInLayoutFile(const char* pszName); // +0x178
    virtual void S048(); virtual void S049(); virtual void S050(); virtual void S051(); virtual void S052();
    virtual void S053(); virtual void S054(); virtual void S055(); virtual void S056(); virtual void S057();
    virtual void S058(); virtual void S059(); virtual void S060(); virtual void S061(); virtual void S062();
    virtual void S063(); virtual void S064(); virtual void S065(); virtual void S066(); virtual void S067();
    virtual void S068(); virtual void S069(); virtual void S070(); virtual void S071(); virtual void S072();
    virtual void S073(); virtual void S074(); virtual void S075(); virtual void S076(); virtual void S077();
    virtual void S078(); virtual void S079(); virtual void S080(); virtual void S081(); virtual void S082();
    virtual void S083(); virtual void S084(); virtual void S085(); virtual void S086(); virtual void S087();
    virtual void S088(); virtual void S089(); virtual void S090(); virtual void S091(); virtual void S092();
    virtual void S093(); virtual void S094(); virtual void S095(); virtual void S096(); virtual void S097();
    virtual void S098(); virtual void S099(); virtual void S100(); virtual void S101(); virtual void S102();
    virtual void S103(); virtual void S104(); virtual void S105(); virtual void S106(); virtual void S107();
    virtual void S108(); virtual void S109(); virtual void S110(); virtual void S111(); virtual void S112();
    virtual void S113(); virtual void S114(); virtual void S115(); virtual void S116(); virtual void S117();
    virtual void S118(); virtual void S119(); virtual void S120(); virtual void S121(); virtual void S122();
    virtual void S123(); virtual void S124(); virtual void S125(); virtual void S126(); virtual void S127();
    virtual void S128(); virtual void S129(); virtual void S130(); virtual void S131(); virtual void S132();
    virtual void S133(); virtual void S134(); virtual void S135(); virtual void S136(); virtual void S137();
    virtual void S138(); virtual void S139(); virtual void S140(); virtual void S141(); virtual void S142();
    virtual void S143(); virtual void S144(); virtual void S145(); virtual void S146(); virtual void S147();
    virtual void S148(); virtual void S149(); virtual void S150(); virtual void S151(); virtual void S152();
    virtual void S153(); virtual void S154(); virtual void S155(); virtual void S156(); virtual void S157();
    virtual void S158(); virtual void S159(); virtual void S160(); virtual void S161(); virtual void S162();
    virtual void S163(); virtual void S164(); virtual void S165(); virtual void S166(); virtual void S167();
    virtual void S168(); virtual void S169(); virtual void S170(); virtual void S171(); virtual void S172();
    virtual void S173(); virtual void S174(); virtual void S175(); virtual void S176(); virtual void S177();
    virtual void S178(); virtual void S179(); virtual void S180(); virtual void S181();
    virtual void SetFocus(); // +0x5b0
};

class IUIEngineContextMenu {
public:
    virtual void E00(); virtual void E01(); virtual void E02(); virtual void E03(); virtual void E04();
    virtual void E05(); virtual void E06(); virtual void E07(); virtual void E08(); virtual void E09();
    virtual void E10(); virtual void E11(); virtual void E12(); virtual void E13(); virtual void E14();
    virtual void E15(); virtual void E16(); virtual void E17(); virtual void E18(); virtual void E19();
    virtual void E20(); virtual void E21(); virtual void E22(); virtual void E23(); virtual void E24();
    virtual void E25(); virtual void E26(); virtual void E27(); virtual void E28(); virtual void E29();
    virtual void E30(); virtual void E31(); virtual void E32(); virtual void E33(); virtual void E34();
    virtual CUIPanel* GetPanelFromHandle(const CPanelHandle& handle); // +0x118
};

extern IUIEngineContextMenu* g_pUIEngine; // client.dll:0x1121670

struct CPanelPtr {
    mutable CPanelHandle m_Handle;

    CUIPanel* GetUIPanel() const {
        if (m_Handle != g_InvalidPanelHandle && g_pUIEngine) {
            CUIPanel* pPanel = g_pUIEngine->GetPanelFromHandle(m_Handle);
            if (pPanel) {
                return pPanel;
            }
            m_Handle = g_InvalidPanelHandle;
        }
        return nullptr;
    }
    CPanel2D* Get() const {
        CUIPanel* pPanel = GetUIPanel();
        return pPanel ? pPanel->GetClientPanel() : nullptr;
    }
};

class CPanel2D {
public:
    CPanel2D(void* pOwner, const char* pszID, CPanel2D* pParent); // client.dll:0xb64840
    virtual ~CPanel2D();
    CUIPanel* m_pPanel;     // +0x08
    void* m_pReserved[7];   // +0x10..+0x47
};
static_assert(sizeof(CPanel2D) == 0x48, "CPanel2D size");

class CUI_ContextMenu_Base : public CPanel2D {
public:
    CUI_ContextMenu_Base(void* pOwner, const char* pszID, CPanel2D* pParent)
        : CPanel2D(pOwner, pszID, pParent) {
        m_pPanel->LoadLayout("file://{resources}/layout/context_menus/context_menu_base.xml", 0, 0);
        CUIPanel* pContents = m_pPanel->FindChildInLayoutFile("Contents");
        m_pContents = pContents ? pContents->GetClientPanel() : nullptr;
    }
    virtual ~CUI_ContextMenu_Base();

    void SetTarget(const CPanelPtr* pTarget); // client.dll:0xb65a50

    CPanel2D* m_pContents; // +0x48
};
static_assert(sizeof(CUI_ContextMenu_Base) == 0x50, "CUI_ContextMenu_Base size");

class CDAC_UI_ContextMenu_Party : public CUI_ContextMenu_Base {
public:
    static void* operator new(size_t nSize) {
        return g_pMemAlloc->Alloc(nSize);
    }

    CDAC_UI_ContextMenu_Party(void* pOwner, CPanel2D* pParent)
        : CUI_ContextMenu_Base(pOwner, "PartyContextMenu", pParent) {
        InitPartyContextMenu();
    }
    virtual ~CDAC_UI_ContextMenu_Party();

    void InitPartyContextMenu(); // client.dll:0x11a840
};
static_assert(sizeof(CDAC_UI_ContextMenu_Party) == 0x50, "CDAC_UI_ContextMenu_Party size");

class CPartyContextMenuHost {
public:
    bool CanShowPartyContextMenu(const CPanelPtr* pTarget); // client.dll:0x93b740
    bool ShowPartyContextMenu(const CPanelPtr* pTarget);
};

bool CPartyContextMenuHost::ShowPartyContextMenu(const CPanelPtr* pTarget) {
    if (!CanShowPartyContextMenu(pTarget)) {
        return false;
    }
    CDAC_UI_ContextMenu_Party* pMenu = new CDAC_UI_ContextMenu_Party(this, pTarget->Get());
    pMenu->SetTarget(pTarget);
    pMenu->m_pPanel->SetVisible(true);
    pMenu->m_pPanel->SetFocus();
    return true;
}
