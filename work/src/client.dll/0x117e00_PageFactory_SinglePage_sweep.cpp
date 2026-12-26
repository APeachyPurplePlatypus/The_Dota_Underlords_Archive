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

class CPageS10 : public CPageBase {
public:
    CPageS10(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_pPanel->LoadLayout("s10", 0, 0); }
    virtual ~CPageS10();
    bool m_tail;
};
CPageS10* CreatePage10(void* pOwner, CParentPanel* pParent) {
    return new CPageS10(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS11 : public CPageBase {
public:
    CPageS11(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_pPanel->LoadLayout("s11", 0, 0); }
    virtual ~CPageS11();
    bool m_tail;
};
CPageS11* CreatePage11(void* pOwner, CParentPanel* pParent) {
    return new CPageS11(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS12 : public CPageBase {
public:
    CPageS12(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_pPanel->LoadLayout("s12", 0, 0); }
    virtual ~CPageS12();
    int m_tail;
};
CPageS12* CreatePage12(void* pOwner, CParentPanel* pParent) {
    return new CPageS12(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS13 : public CPageBase {
public:
    CPageS13(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_pPanel->LoadLayout("s13", 0, 0); }
    virtual ~CPageS13();
    int m_tail;
};
CPageS13* CreatePage13(void* pOwner, CParentPanel* pParent) {
    return new CPageS13(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS14 : public CPageBase {
public:
    CPageS14(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_pPanel->LoadLayout("s14", 0, 0); }
    virtual ~CPageS14();
    short m_tail;
};
CPageS14* CreatePage14(void* pOwner, CParentPanel* pParent) {
    return new CPageS14(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS15 : public CPageBase {
public:
    CPageS15(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_pPanel->LoadLayout("s15", 0, 0); }
    virtual ~CPageS15();
    short m_tail;
};
CPageS15* CreatePage15(void* pOwner, CParentPanel* pParent) {
    return new CPageS15(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS16 : public CPageBase {
public:
    CPageS16(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_pPanel->LoadLayout("s16", 0, 0); }
    virtual ~CPageS16();
    void* m_p0;
};
CPageS16* CreatePage16(void* pOwner, CParentPanel* pParent) {
    return new CPageS16(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS17 : public CPageBase {
public:
    CPageS17(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_pPanel->LoadLayout("s17", 0, 0); }
    virtual ~CPageS17();
    void* m_p0;
};
CPageS17* CreatePage17(void* pOwner, CParentPanel* pParent) {
    return new CPageS17(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS18 : public CPageBase {
public:
    CPageS18(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_tail = 0; m_pPanel->LoadLayout("s18", 0, 0); }
    virtual ~CPageS18();
    void* m_p0;
    bool m_tail;
};
CPageS18* CreatePage18(void* pOwner, CParentPanel* pParent) {
    return new CPageS18(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS19 : public CPageBase {
public:
    CPageS19(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_p0 = 0; m_pPanel->LoadLayout("s19", 0, 0); }
    virtual ~CPageS19();
    void* m_p0;
    bool m_tail;
};
CPageS19* CreatePage19(void* pOwner, CParentPanel* pParent) {
    return new CPageS19(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS20 : public CPageBase {
public:
    CPageS20(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_tail = 0; m_pPanel->LoadLayout("s20", 0, 0); }
    virtual ~CPageS20();
    void* m_p0;
    int m_tail;
};
CPageS20* CreatePage20(void* pOwner, CParentPanel* pParent) {
    return new CPageS20(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS21 : public CPageBase {
public:
    CPageS21(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_p0 = 0; m_pPanel->LoadLayout("s21", 0, 0); }
    virtual ~CPageS21();
    void* m_p0;
    int m_tail;
};
CPageS21* CreatePage21(void* pOwner, CParentPanel* pParent) {
    return new CPageS21(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS22 : public CPageBase {
public:
    CPageS22(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_tail = 0; m_pPanel->LoadLayout("s22", 0, 0); }
    virtual ~CPageS22();
    void* m_p0;
    short m_tail;
};
CPageS22* CreatePage22(void* pOwner, CParentPanel* pParent) {
    return new CPageS22(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS23 : public CPageBase {
public:
    CPageS23(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_p0 = 0; m_pPanel->LoadLayout("s23", 0, 0); }
    virtual ~CPageS23();
    void* m_p0;
    short m_tail;
};
CPageS23* CreatePage23(void* pOwner, CParentPanel* pParent) {
    return new CPageS23(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS24 : public CPageBase {
public:
    CPageS24(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_p1 = 0; m_pPanel->LoadLayout("s24", 0, 0); }
    virtual ~CPageS24();
    void* m_p0;
    void* m_p1;
};
CPageS24* CreatePage24(void* pOwner, CParentPanel* pParent) {
    return new CPageS24(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS25 : public CPageBase {
public:
    CPageS25(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_p1 = 0; m_pPanel->LoadLayout("s25", 0, 0); }
    virtual ~CPageS25();
    void* m_p0;
    void* m_p1;
};
CPageS25* CreatePage25(void* pOwner, CParentPanel* pParent) {
    return new CPageS25(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CDAC_UI_CityCrawl_Challenge : public CPageBase {
public:
    CDAC_UI_CityCrawl_Challenge(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_p1 = 0; m_tail = 0; m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_citycrawl_challenge.xml", 0, 0); }
    virtual ~CDAC_UI_CityCrawl_Challenge();
    void* m_p0;
    void* m_p1;
    bool m_tail;
};
CDAC_UI_CityCrawl_Challenge* CreatePage26(void* pOwner, CParentPanel* pParent) {
    return new CDAC_UI_CityCrawl_Challenge(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS27 : public CPageBase {
public:
    CPageS27(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_p0 = 0; m_p1 = 0; m_pPanel->LoadLayout("s27", 0, 0); }
    virtual ~CPageS27();
    void* m_p0;
    void* m_p1;
    bool m_tail;
};
CPageS27* CreatePage27(void* pOwner, CParentPanel* pParent) {
    return new CPageS27(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS28 : public CPageBase {
public:
    CPageS28(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_p1 = 0; m_tail = 0; m_pPanel->LoadLayout("s28", 0, 0); }
    virtual ~CPageS28();
    void* m_p0;
    void* m_p1;
    int m_tail;
};
CPageS28* CreatePage28(void* pOwner, CParentPanel* pParent) {
    return new CPageS28(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS29 : public CPageBase {
public:
    CPageS29(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_p0 = 0; m_p1 = 0; m_pPanel->LoadLayout("s29", 0, 0); }
    virtual ~CPageS29();
    void* m_p0;
    void* m_p1;
    int m_tail;
};
CPageS29* CreatePage29(void* pOwner, CParentPanel* pParent) {
    return new CPageS29(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS30 : public CPageBase {
public:
    CPageS30(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_p1 = 0; m_tail = 0; m_pPanel->LoadLayout("s30", 0, 0); }
    virtual ~CPageS30();
    void* m_p0;
    void* m_p1;
    short m_tail;
};
CPageS30* CreatePage30(void* pOwner, CParentPanel* pParent) {
    return new CPageS30(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS31 : public CPageBase {
public:
    CPageS31(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_p0 = 0; m_p1 = 0; m_pPanel->LoadLayout("s31", 0, 0); }
    virtual ~CPageS31();
    void* m_p0;
    void* m_p1;
    short m_tail;
};
CPageS31* CreatePage31(void* pOwner, CParentPanel* pParent) {
    return new CPageS31(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS32 : public CPageBase {
public:
    CPageS32(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_p1 = 0; m_p2 = 0; m_pPanel->LoadLayout("s32", 0, 0); }
    virtual ~CPageS32();
    void* m_p0;
    void* m_p1;
    void* m_p2;
};
CPageS32* CreatePage32(void* pOwner, CParentPanel* pParent) {
    return new CPageS32(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS33 : public CPageBase {
public:
    CPageS33(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_p1 = 0; m_p2 = 0; m_pPanel->LoadLayout("s33", 0, 0); }
    virtual ~CPageS33();
    void* m_p0;
    void* m_p1;
    void* m_p2;
};
CPageS33* CreatePage33(void* pOwner, CParentPanel* pParent) {
    return new CPageS33(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS34 : public CPageBase {
public:
    CPageS34(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_p1 = 0; m_p2 = 0; m_tail = 0; m_pPanel->LoadLayout("s34", 0, 0); }
    virtual ~CPageS34();
    void* m_p0;
    void* m_p1;
    void* m_p2;
    bool m_tail;
};
CPageS34* CreatePage34(void* pOwner, CParentPanel* pParent) {
    return new CPageS34(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS35 : public CPageBase {
public:
    CPageS35(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_p0 = 0; m_p1 = 0; m_p2 = 0; m_pPanel->LoadLayout("s35", 0, 0); }
    virtual ~CPageS35();
    void* m_p0;
    void* m_p1;
    void* m_p2;
    bool m_tail;
};
CPageS35* CreatePage35(void* pOwner, CParentPanel* pParent) {
    return new CPageS35(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS36 : public CPageBase {
public:
    CPageS36(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_p1 = 0; m_p2 = 0; m_tail = 0; m_pPanel->LoadLayout("s36", 0, 0); }
    virtual ~CPageS36();
    void* m_p0;
    void* m_p1;
    void* m_p2;
    int m_tail;
};
CPageS36* CreatePage36(void* pOwner, CParentPanel* pParent) {
    return new CPageS36(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS37 : public CPageBase {
public:
    CPageS37(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_p0 = 0; m_p1 = 0; m_p2 = 0; m_pPanel->LoadLayout("s37", 0, 0); }
    virtual ~CPageS37();
    void* m_p0;
    void* m_p1;
    void* m_p2;
    int m_tail;
};
CPageS37* CreatePage37(void* pOwner, CParentPanel* pParent) {
    return new CPageS37(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS38 : public CPageBase {
public:
    CPageS38(CPanel* p, void* o) : CPageBase(p, o) { m_p0 = 0; m_p1 = 0; m_p2 = 0; m_tail = 0; m_pPanel->LoadLayout("s38", 0, 0); }
    virtual ~CPageS38();
    void* m_p0;
    void* m_p1;
    void* m_p2;
    short m_tail;
};
CPageS38* CreatePage38(void* pOwner, CParentPanel* pParent) {
    return new CPageS38(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageS39 : public CPageBase {
public:
    CPageS39(CPanel* p, void* o) : CPageBase(p, o) { m_tail = 0; m_p0 = 0; m_p1 = 0; m_p2 = 0; m_pPanel->LoadLayout("s39", 0, 0); }
    virtual ~CPageS39();
    void* m_p0;
    void* m_p1;
    void* m_p2;
    short m_tail;
};
CPageS39* CreatePage39(void* pOwner, CParentPanel* pParent) {
    return new CPageS39(pParent ? pParent->GetPanel() : 0, pOwner);
}
