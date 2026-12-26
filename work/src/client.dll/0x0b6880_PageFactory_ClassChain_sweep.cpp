// FUN_0b6880 family (client.dll): panel-page factories. Allocate the page, build the three-level
// page class chain inline (each level configures the owned panel) and load the layout xml.
// src: str "file://{resources}/layout/dac_db_page_heropedia_creeps.xml"
class IMemAlloc { public: virtual void* Unused0(); virtual void* Alloc(unsigned long long nSize); };
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
class CParentPanel;
class CPanel { public: virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void LoadLayout(const char* pszPath, int nFlags, int nParam); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual CParentPanel* FindChild(const char* pszName); virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59(); virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63(); virtual void Slot64(); virtual void Slot65(); virtual void Slot66(); virtual void Slot67(); virtual void Slot68(); virtual void Slot69(); virtual void Slot70(); virtual void Slot71(); virtual void Slot72(); virtual void Slot73(); virtual void Slot74(); virtual void Slot75(); virtual void Slot76(); virtual void Slot77(); virtual void Slot78(); virtual void Slot79(); virtual void Slot80(); virtual void Slot81(); virtual void Slot82(); virtual void Slot83(); virtual void Slot84(); virtual void Slot85(); virtual void Slot86(); virtual void Slot87(); virtual void Slot88(); virtual void Slot89(); virtual void Slot90(); virtual void Slot91(); virtual void Slot92(); virtual void Slot93(); virtual void Slot94(); virtual void Slot95(); virtual void Slot96(); virtual void Slot97(); virtual void Slot98(); virtual void Slot99(); virtual void Slot100(); virtual void Slot101(); virtual void Slot102(); virtual void Slot103(); virtual void Slot104(); virtual void Slot105(); virtual void Slot106(); virtual void Slot107(); virtual void Slot108(); virtual void Slot109(); virtual void Slot110(); virtual void Slot111(); virtual void Slot112(); virtual void Slot113(); virtual void Slot114(); virtual void Slot115(); virtual void Slot116(); virtual void Slot117(); virtual void Slot118(); virtual void Slot119(); virtual void Slot120(); virtual void Slot121(); virtual void Slot122(); virtual void Slot123(); virtual void Slot124(); virtual void Slot125(); virtual void Slot126(); virtual void Slot127(); virtual void Slot128(); virtual void Slot129(); virtual void Slot130(); virtual void Slot131(); virtual void Slot132(); virtual void Slot133(); virtual void Slot134(); virtual void Slot135(); virtual void Slot136(); virtual void Slot137(); virtual void Slot138(); virtual void Slot139(); virtual void Slot140(); virtual void Slot141(); virtual void Slot142(); virtual void Slot143(); virtual void Slot144(); virtual void Slot145(); virtual void Slot146(); virtual void Slot147(); virtual void Slot148(); virtual void Slot149(); virtual void Slot150(); virtual void Slot151(); virtual void Slot152(); virtual void Slot153(); virtual void Slot154(); virtual void Slot155(); virtual void Slot156(); virtual void Slot157(); virtual void Slot158(); virtual void Slot159(); virtual void Slot160(); virtual void Slot161(); virtual void Slot162(); virtual void Slot163(); virtual void Slot164(); virtual void Slot165(); virtual void SetEnabled(bool bEnabled); virtual void Slot167(); virtual void Slot168(); virtual void Slot169(); virtual void Slot170(); virtual void Slot171(); virtual void Slot172(); virtual void Slot173(); virtual void Slot174(); virtual void Slot175(); virtual void Slot176(); virtual void Slot177(); virtual void Slot178(); virtual void Slot179(); virtual void Slot180(); virtual void Slot181(); virtual void Slot182(); virtual void Slot183(); virtual void Slot184(); virtual void Slot185(); virtual void Slot186(); virtual void Slot187(); virtual void Slot188(); virtual void Slot189(); virtual void Slot190(); virtual void Slot191(); virtual void Slot192(); virtual void Slot193(); virtual void Slot194(); virtual void Slot195(); virtual void Slot196(); virtual void Slot197(); virtual void Slot198(); virtual void Slot199(); virtual void Slot200(); virtual void Slot201(); virtual void Slot202(); virtual void Slot203(); virtual void Slot204(); virtual void Slot205(); virtual void Slot206(); virtual void Slot207(); virtual void Slot208(); virtual void Slot209(); virtual void Slot210(); virtual void Slot211(); virtual void Slot212(); virtual void Slot213(); virtual void Slot214(); virtual void Slot215(); virtual void Slot216(); virtual void Slot217(); virtual void Slot218(); virtual void Slot219(); virtual void Slot220(); virtual void Slot221(); virtual void Slot222(); virtual void Slot223(); virtual void Slot224(); virtual void Slot225(); virtual void Slot226(); virtual void Slot227(); virtual void Slot228(); virtual void Slot229(); virtual void Slot230(); virtual void Slot231(); virtual void Slot232(); virtual void SetScale(float flScale); };
class CParentPanel { public: virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual CPanel* GetPanel(); };
class CPageBase {
public:
    CPageBase(CPanel* pPanel, void* pOwner);
    virtual ~CPageBase();
    static void* operator new(unsigned long long nSize) { return g_pMemAlloc->Alloc(nSize); }
    CPanel* m_pPanel;
    void* m_pReserved[2];
};
extern const float k_flScale;

class CUI_Page : public CPageBase {
public:
    CUI_Page(CPanel* p, void* o) : CPageBase(p, o) { m_nA = 0; m_pPanel->SetScale(1.0f); m_pPanel->SetEnabled(true); }
    virtual ~CUI_Page();
    int m_nA;
};
class CDAC_DB_Page : public CUI_Page {
public:
    CDAC_DB_Page(CPanel* p, void* o) : CUI_Page(p, o) { m_pPanel->SetScale(1.0f); m_pPanel->SetEnabled(true); }
    virtual ~CDAC_DB_Page();
};
class CDAC_DB_Page_Heropedia_Creeps : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Heropedia_Creeps(CPanel* p, void* o) : CDAC_DB_Page(p, o) { m_bLoaded = false; m_pPanel->LoadLayout("file://{resources}/layout/dac_db_page_heropedia_creeps.xml", 0, 0); }
    virtual ~CDAC_DB_Page_Heropedia_Creeps();
    bool m_bLoaded;
};
CDAC_DB_Page_Heropedia_Creeps* CreatePage0(void* pOwner, CParentPanel* pParent) {
    return new CDAC_DB_Page_Heropedia_Creeps(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageA1 : public CPageBase {
public:
    CPageA1(CPanel* p, void* o) : CPageBase(p, o) { m_nA = 0; m_pPanel->SetScale(1.0f); m_pPanel->SetEnabled(true); }
    virtual ~CPageA1();
    int m_nA;
};
class CPageB1 : public CPageA1 {
public:
    CPageB1(CPanel* p, void* o) : CPageA1(p, o) { m_pPanel->SetScale(1.0f); m_pPanel->SetEnabled(true); }
    virtual ~CPageB1();
};
class CPageC1 : public CPageB1 {
public:
    CPageC1(CPanel* p, void* o) : CPageB1(p, o) { m_pPanel->LoadLayout("s1", 0, 0); }
    virtual ~CPageC1();
    
};
CPageC1* CreatePage1(void* pOwner, CParentPanel* pParent) {
    return new CPageC1(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageA2 : public CPageBase {
public:
    CPageA2(CPanel* p, void* o) : CPageBase(p, o) { m_nA = 0; m_pPanel->SetScale(1.0f); m_pPanel->SetEnabled(true); }
    virtual ~CPageA2();
    int m_nA;
};
class CPageB2 : public CPageA2 {
public:
    CPageB2(CPanel* p, void* o) : CPageA2(p, o) { m_pPanel->SetScale(1.0f); m_pPanel->SetEnabled(true); }
    virtual ~CPageB2();
};
class CPageC2 : public CPageB2 {
public:
    CPageC2(CPanel* p, void* o) : CPageB2(p, o) {
        m_bLoaded = false;
        m_pPanel->LoadLayout("s2", 0, 0);
        CParentPanel* pChild = m_pPanel->FindChild("c2");
        m_pChild = pChild ? pChild->GetPanel() : 0;
    }
    virtual ~CPageC2();
    bool m_bLoaded;
    CPanel* m_pChild;
};
CPageC2* CreatePage2(void* pOwner, CParentPanel* pParent) {
    return new CPageC2(pParent ? pParent->GetPanel() : 0, pOwner);
}
