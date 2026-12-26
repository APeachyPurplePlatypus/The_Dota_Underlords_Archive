// FUN_0b6880 family (client.dll): panel-page factories. Allocate the page, build the three-level
// page class chain inline (each level configures the owned panel) and load the layout xml.
// src: str "file://{resources}/layout/dac_db_page_heropedia_creeps.xml"
class IMemAlloc { public: virtual void* Unused0(); virtual void* Alloc(unsigned long long nSize); };
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
struct CPanelEventName { unsigned short m_nId; };
struct CEventDelegate { void* m_pTarget; void (*m_pfnHandler)(); };
class CEventManager { public: virtual void E0(); virtual void E1(); virtual void E2(); virtual void E3(); virtual void E4(); virtual void E5(); virtual void E6(); virtual void E7(); virtual void E8(); virtual void E9(); virtual void E10(); virtual void E11(); virtual void E12(); virtual void E13(); virtual void E14(); virtual void E15(); virtual void E16(); virtual void E17(); virtual void E18(); virtual void E19(); virtual void E20(); virtual void E21(); virtual void E22(); virtual void E23(); virtual void E24(); virtual void E25(); virtual void E26(); virtual void E27(); virtual void E28(); virtual void E29(); virtual void E30(); virtual void E31(); virtual void E32(); virtual void E33(); virtual void E34(); virtual void E35(); virtual void E36(); virtual void E37(); virtual void E38(); virtual void E39(); virtual void E40(); virtual void E41(); virtual void E42(); virtual void E43(); virtual void E44(); virtual void Register(const CPanelEventName* pName, CEventDelegate* pDelegate); };
class CParentPanel;
class CPanel { public: virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void LoadLayout(const char* pszPath, int nFlags, int nParam); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual CParentPanel* FindChild(const char* pszName); virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59(); virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63(); virtual void Slot64(); virtual void Slot65(); virtual void Slot66(); virtual void Slot67(); virtual void Slot68(); virtual void Slot69(); virtual void Slot70(); virtual void Slot71(); virtual void Slot72(); virtual void Slot73(); virtual void Slot74(); virtual void Slot75(); virtual void Slot76(); virtual void Slot77(); virtual void Slot78(); virtual void Slot79(); virtual void Slot80(); virtual void Slot81(); virtual void Slot82(); virtual void Slot83(); virtual void Slot84(); virtual void Slot85(); virtual void Slot86(); virtual void Slot87(); virtual void Slot88(); virtual void Slot89(); virtual void Slot90(); virtual void Slot91(); virtual void Slot92(); virtual void Slot93(); virtual void Slot94(); virtual void Slot95(); virtual void Slot96(); virtual void Slot97(); virtual void Slot98(); virtual void Slot99(); virtual void Slot100(); virtual void Slot101(); virtual void Slot102(); virtual void Slot103(); virtual void Slot104(); virtual void Slot105(); virtual void Slot106(); virtual void Slot107(); virtual void Slot108(); virtual void Slot109(); virtual void Slot110(); virtual void Slot111(); virtual void Slot112(); virtual void Slot113(); virtual void Slot114(); virtual void Slot115(); virtual void Slot116(); virtual void Slot117(); virtual void Slot118(); virtual void Slot119(); virtual void Slot120(); virtual void Slot121(); virtual void Slot122(); virtual void Slot123(); virtual void Slot124(); virtual void Slot125(); virtual void Slot126(); virtual void Slot127(); virtual void Slot128(); virtual void Slot129(); virtual void Slot130(); virtual void Slot131(); virtual void Slot132(); virtual void Slot133(); virtual void Slot134(); virtual void Slot135(); virtual void Slot136(); virtual void Slot137(); virtual void Slot138(); virtual void Slot139(); virtual void Slot140(); virtual void Slot141(); virtual void Slot142(); virtual void Slot143(); virtual void Slot144(); virtual void Slot145(); virtual void Slot146(); virtual void Slot147(); virtual void Slot148(); virtual void Slot149(); virtual void Slot150(); virtual void Slot151(); virtual void Slot152(); virtual void Slot153(); virtual void Slot154(); virtual void Slot155(); virtual void Slot156(); virtual void Slot157(); virtual void Slot158(); virtual void Slot159(); virtual void Slot160(); virtual void Slot161(); virtual void Slot162(); virtual void Slot163(); virtual void Slot164(); virtual void Slot165(); virtual void SetEnabled(bool bEnabled); virtual void Slot167(); virtual void Slot168(); virtual void Slot169(); virtual void Slot170(); virtual void Slot171(); virtual void Slot172(); virtual void Slot173(); virtual void Slot174(); virtual void Slot175(); virtual void Slot176(); virtual void Slot177(); virtual void Slot178(); virtual void Slot179(); virtual void Slot180(); virtual void Slot181(); virtual void Slot182(); virtual void Slot183(); virtual void Slot184(); virtual void Slot185(); virtual void Slot186(); virtual void Slot187(); virtual void Slot188(); virtual void Slot189(); virtual void Slot190(); virtual void Slot191(); virtual void Slot192(); virtual void Slot193(); virtual void Slot194(); virtual void Slot195(); virtual void Slot196(); virtual void Slot197(); virtual void Slot198(); virtual void Slot199(); virtual void Slot200(); virtual void Slot201(); virtual void Slot202(); virtual void SetMode(int nMode); virtual void Slot204(); virtual void Slot205(); virtual void Slot206(); virtual void Slot207(); virtual void Slot208(); virtual void Slot209(); virtual void Slot210(); virtual void Slot211(); virtual void Slot212(); virtual void Slot213(); virtual void Slot214(); virtual void Slot215(); virtual void Slot216(); virtual void Slot217(); virtual void Slot218(); virtual void Slot219(); virtual void Slot220(); virtual void Slot221(); virtual void Slot222(); virtual void Slot223(); virtual void Slot224(); virtual void Slot225(); virtual void Slot226(); virtual void Slot227(); virtual void Slot228(); virtual void Slot229(); virtual void Slot230(); virtual void Slot231(); virtual void Slot232(); virtual void SetScale(float flScale); };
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

extern CEventManager* g_pEventManager;
extern CPanelEventName g_EventName0;
extern void PageHandler0();
extern CPanelEventName g_EventName1;
extern void PageHandler1();
extern CPanelEventName g_EventName2;
extern void PageHandler2();
extern CPanelEventName g_EventName3;
extern void PageHandler3();

class CPageE0 : public CPageBase {
public:
    CPageE0(CPanel* p, void* o) : CPageBase(p, o) {
        
        m_pPanel->LoadLayout("s0", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE0();
    
};
CPageE0* CreatePageE0(void* pOwner, CParentPanel* pParent) {
    return new CPageE0(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE1 : public CPageBase {
public:
    CPageE1(CPanel* p, void* o) : CPageBase(p, o) {
        
        m_pPanel->LoadLayout("s1", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE1();
    
};
CPageE1* CreatePageE1(void* pOwner, CParentPanel* pParent) {
    return new CPageE1(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE2 : public CPageBase {
public:
    CPageE2(CPanel* p, void* o) : CPageBase(p, o) {
        
        m_pPanel->LoadLayout("s2", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE2();
    
};
CPageE2* CreatePageE2(void* pOwner, CParentPanel* pParent) {
    return new CPageE2(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE3 : public CPageBase {
public:
    CPageE3(CPanel* p, void* o) : CPageBase(p, o) {
        
        m_pPanel->LoadLayout("s3", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler3 };
            CPanelEventName name = g_EventName3;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE3();
    
};
CPageE3* CreatePageE3(void* pOwner, CParentPanel* pParent) {
    return new CPageE3(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE4 : public CPageBase {
public:
    CPageE4(CPanel* p, void* o) : CPageBase(p, o) {
        m_bFlag = false; 
        m_pPanel->LoadLayout("s4", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE4();
    bool m_bFlag;
};
CPageE4* CreatePageE4(void* pOwner, CParentPanel* pParent) {
    return new CPageE4(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE5 : public CPageBase {
public:
    CPageE5(CPanel* p, void* o) : CPageBase(p, o) {
        m_bFlag = false; 
        m_pPanel->LoadLayout("s5", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE5();
    bool m_bFlag;
};
CPageE5* CreatePageE5(void* pOwner, CParentPanel* pParent) {
    return new CPageE5(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE6 : public CPageBase {
public:
    CPageE6(CPanel* p, void* o) : CPageBase(p, o) {
        m_bFlag = false; 
        m_pPanel->LoadLayout("s6", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE6();
    bool m_bFlag;
};
CPageE6* CreatePageE6(void* pOwner, CParentPanel* pParent) {
    return new CPageE6(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE7 : public CPageBase {
public:
    CPageE7(CPanel* p, void* o) : CPageBase(p, o) {
        m_bFlag = false; 
        m_pPanel->LoadLayout("s7", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler3 };
            CPanelEventName name = g_EventName3;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE7();
    bool m_bFlag;
};
CPageE7* CreatePageE7(void* pOwner, CParentPanel* pParent) {
    return new CPageE7(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE8 : public CPageBase {
public:
    CPageE8(CPanel* p, void* o) : CPageBase(p, o) {
        m_nMode = 0; 
        m_pPanel->LoadLayout("s8", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE8();
    int m_nMode;
};
CPageE8* CreatePageE8(void* pOwner, CParentPanel* pParent) {
    return new CPageE8(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE9 : public CPageBase {
public:
    CPageE9(CPanel* p, void* o) : CPageBase(p, o) {
        m_nMode = 0; 
        m_pPanel->LoadLayout("s9", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE9();
    int m_nMode;
};
CPageE9* CreatePageE9(void* pOwner, CParentPanel* pParent) {
    return new CPageE9(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE10 : public CPageBase {
public:
    CPageE10(CPanel* p, void* o) : CPageBase(p, o) {
        m_nMode = 0; 
        m_pPanel->LoadLayout("s10", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE10();
    int m_nMode;
};
CPageE10* CreatePageE10(void* pOwner, CParentPanel* pParent) {
    return new CPageE10(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE11 : public CPageBase {
public:
    CPageE11(CPanel* p, void* o) : CPageBase(p, o) {
        m_nMode = 0; 
        m_pPanel->LoadLayout("s11", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler3 };
            CPanelEventName name = g_EventName3;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE11();
    int m_nMode;
};
CPageE11* CreatePageE11(void* pOwner, CParentPanel* pParent) {
    return new CPageE11(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE12 : public CPageBase {
public:
    CPageE12(CPanel* p, void* o) : CPageBase(p, o) {
        m_nMode = 3; 
        m_pPanel->LoadLayout("s12", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE12();
    int m_nMode;
};
CPageE12* CreatePageE12(void* pOwner, CParentPanel* pParent) {
    return new CPageE12(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE13 : public CPageBase {
public:
    CPageE13(CPanel* p, void* o) : CPageBase(p, o) {
        m_nMode = 3; 
        m_pPanel->LoadLayout("s13", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE13();
    int m_nMode;
};
CPageE13* CreatePageE13(void* pOwner, CParentPanel* pParent) {
    return new CPageE13(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CDAC_DB_Control_Intro_Logo : public CPageBase {
public:
    CDAC_DB_Control_Intro_Logo(CPanel* p, void* o) : CPageBase(p, o) {
        m_nMode = 3; 
        m_pPanel->LoadLayout("file://{resources}/layout/dac_db_control_intro_logo.xml", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CDAC_DB_Control_Intro_Logo();
    int m_nMode;
};
CDAC_DB_Control_Intro_Logo* CreatePageE14(void* pOwner, CParentPanel* pParent) {
    return new CDAC_DB_Control_Intro_Logo(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE15 : public CPageBase {
public:
    CPageE15(CPanel* p, void* o) : CPageBase(p, o) {
        m_nMode = 3; 
        m_pPanel->LoadLayout("s15", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler3 };
            CPanelEventName name = g_EventName3;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE15();
    int m_nMode;
};
CPageE15* CreatePageE15(void* pOwner, CParentPanel* pParent) {
    return new CPageE15(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE16 : public CPageBase {
public:
    CPageE16(CPanel* p, void* o) : CPageBase(p, o) {
        m_pA = 0; 
        m_pPanel->LoadLayout("s16", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE16();
    void* m_pA;
};
CPageE16* CreatePageE16(void* pOwner, CParentPanel* pParent) {
    return new CPageE16(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE17 : public CPageBase {
public:
    CPageE17(CPanel* p, void* o) : CPageBase(p, o) {
        m_pA = 0; 
        m_pPanel->LoadLayout("s17", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE17();
    void* m_pA;
};
CPageE17* CreatePageE17(void* pOwner, CParentPanel* pParent) {
    return new CPageE17(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE18 : public CPageBase {
public:
    CPageE18(CPanel* p, void* o) : CPageBase(p, o) {
        m_pA = 0; 
        m_pPanel->LoadLayout("s18", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE18();
    void* m_pA;
};
CPageE18* CreatePageE18(void* pOwner, CParentPanel* pParent) {
    return new CPageE18(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE19 : public CPageBase {
public:
    CPageE19(CPanel* p, void* o) : CPageBase(p, o) {
        m_pA = 0; 
        m_pPanel->LoadLayout("s19", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler3 };
            CPanelEventName name = g_EventName3;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE19();
    void* m_pA;
};
CPageE19* CreatePageE19(void* pOwner, CParentPanel* pParent) {
    return new CPageE19(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE20 : public CPageBase {
public:
    CPageE20(CPanel* p, void* o) : CPageBase(p, o) {
        m_pA = 0; m_pB = 0; 
        m_pPanel->LoadLayout("s20", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE20();
    void* m_pA; void* m_pB;
};
CPageE20* CreatePageE20(void* pOwner, CParentPanel* pParent) {
    return new CPageE20(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE21 : public CPageBase {
public:
    CPageE21(CPanel* p, void* o) : CPageBase(p, o) {
        m_pA = 0; m_pB = 0; 
        m_pPanel->LoadLayout("s21", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE21();
    void* m_pA; void* m_pB;
};
CPageE21* CreatePageE21(void* pOwner, CParentPanel* pParent) {
    return new CPageE21(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE22 : public CPageBase {
public:
    CPageE22(CPanel* p, void* o) : CPageBase(p, o) {
        m_pA = 0; m_pB = 0; 
        m_pPanel->LoadLayout("s22", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE22();
    void* m_pA; void* m_pB;
};
CPageE22* CreatePageE22(void* pOwner, CParentPanel* pParent) {
    return new CPageE22(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageE23 : public CPageBase {
public:
    CPageE23(CPanel* p, void* o) : CPageBase(p, o) {
        m_pA = 0; m_pB = 0; 
        m_pPanel->LoadLayout("s23", 0, 0);
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler3 };
            CPanelEventName name = g_EventName3;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE23();
    void* m_pA; void* m_pB;
};
CPageE23* CreatePageE23(void* pOwner, CParentPanel* pParent) {
    return new CPageE23(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD24 : public CPageBase {
public:
    CPageD24(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD24();
};
class CPageE24 : public CPageD24 {
public:
    CPageE24(CPanel* p, void* o) : CPageD24(p, o) {
        
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE24();
    
};
CPageE24* CreatePageE24(void* pOwner, CParentPanel* pParent) {
    return new CPageE24(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD25 : public CPageBase {
public:
    CPageD25(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD25();
};
class CPageE25 : public CPageD25 {
public:
    CPageE25(CPanel* p, void* o) : CPageD25(p, o) {
        
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE25();
    
};
CPageE25* CreatePageE25(void* pOwner, CParentPanel* pParent) {
    return new CPageE25(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD26 : public CPageBase {
public:
    CPageD26(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD26();
};
class CPageE26 : public CPageD26 {
public:
    CPageE26(CPanel* p, void* o) : CPageD26(p, o) {
        
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE26();
    
};
CPageE26* CreatePageE26(void* pOwner, CParentPanel* pParent) {
    return new CPageE26(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD27 : public CPageBase {
public:
    CPageD27(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD27();
};
class CPageE27 : public CPageD27 {
public:
    CPageE27(CPanel* p, void* o) : CPageD27(p, o) {
        
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler3 };
            CPanelEventName name = g_EventName3;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE27();
    
};
CPageE27* CreatePageE27(void* pOwner, CParentPanel* pParent) {
    return new CPageE27(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD28 : public CPageBase {
public:
    CPageD28(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD28();
};
class CPageE28 : public CPageD28 {
public:
    CPageE28(CPanel* p, void* o) : CPageD28(p, o) {
        m_bFlag = false; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE28();
    bool m_bFlag;
};
CPageE28* CreatePageE28(void* pOwner, CParentPanel* pParent) {
    return new CPageE28(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD29 : public CPageBase {
public:
    CPageD29(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD29();
};
class CPageE29 : public CPageD29 {
public:
    CPageE29(CPanel* p, void* o) : CPageD29(p, o) {
        m_bFlag = false; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE29();
    bool m_bFlag;
};
CPageE29* CreatePageE29(void* pOwner, CParentPanel* pParent) {
    return new CPageE29(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD30 : public CPageBase {
public:
    CPageD30(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD30();
};
class CPageE30 : public CPageD30 {
public:
    CPageE30(CPanel* p, void* o) : CPageD30(p, o) {
        m_bFlag = false; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE30();
    bool m_bFlag;
};
CPageE30* CreatePageE30(void* pOwner, CParentPanel* pParent) {
    return new CPageE30(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD31 : public CPageBase {
public:
    CPageD31(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD31();
};
class CPageE31 : public CPageD31 {
public:
    CPageE31(CPanel* p, void* o) : CPageD31(p, o) {
        m_bFlag = false; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler3 };
            CPanelEventName name = g_EventName3;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE31();
    bool m_bFlag;
};
CPageE31* CreatePageE31(void* pOwner, CParentPanel* pParent) {
    return new CPageE31(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD32 : public CPageBase {
public:
    CPageD32(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD32();
};
class CPageE32 : public CPageD32 {
public:
    CPageE32(CPanel* p, void* o) : CPageD32(p, o) {
        m_nMode = 0; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE32();
    int m_nMode;
};
CPageE32* CreatePageE32(void* pOwner, CParentPanel* pParent) {
    return new CPageE32(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD33 : public CPageBase {
public:
    CPageD33(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD33();
};
class CPageE33 : public CPageD33 {
public:
    CPageE33(CPanel* p, void* o) : CPageD33(p, o) {
        m_nMode = 0; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE33();
    int m_nMode;
};
CPageE33* CreatePageE33(void* pOwner, CParentPanel* pParent) {
    return new CPageE33(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD34 : public CPageBase {
public:
    CPageD34(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD34();
};
class CPageE34 : public CPageD34 {
public:
    CPageE34(CPanel* p, void* o) : CPageD34(p, o) {
        m_nMode = 0; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE34();
    int m_nMode;
};
CPageE34* CreatePageE34(void* pOwner, CParentPanel* pParent) {
    return new CPageE34(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD35 : public CPageBase {
public:
    CPageD35(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD35();
};
class CPageE35 : public CPageD35 {
public:
    CPageE35(CPanel* p, void* o) : CPageD35(p, o) {
        m_nMode = 0; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler3 };
            CPanelEventName name = g_EventName3;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE35();
    int m_nMode;
};
CPageE35* CreatePageE35(void* pOwner, CParentPanel* pParent) {
    return new CPageE35(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD36 : public CPageBase {
public:
    CPageD36(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD36();
};
class CPageE36 : public CPageD36 {
public:
    CPageE36(CPanel* p, void* o) : CPageD36(p, o) {
        m_nMode = 3; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE36();
    int m_nMode;
};
CPageE36* CreatePageE36(void* pOwner, CParentPanel* pParent) {
    return new CPageE36(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD37 : public CPageBase {
public:
    CPageD37(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD37();
};
class CPageE37 : public CPageD37 {
public:
    CPageE37(CPanel* p, void* o) : CPageD37(p, o) {
        m_nMode = 3; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE37();
    int m_nMode;
};
CPageE37* CreatePageE37(void* pOwner, CParentPanel* pParent) {
    return new CPageE37(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD38 : public CPageBase {
public:
    CPageD38(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD38();
};
class CPageE38 : public CPageD38 {
public:
    CPageE38(CPanel* p, void* o) : CPageD38(p, o) {
        m_nMode = 3; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE38();
    int m_nMode;
};
CPageE38* CreatePageE38(void* pOwner, CParentPanel* pParent) {
    return new CPageE38(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD39 : public CPageBase {
public:
    CPageD39(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD39();
};
class CPageE39 : public CPageD39 {
public:
    CPageE39(CPanel* p, void* o) : CPageD39(p, o) {
        m_nMode = 3; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler3 };
            CPanelEventName name = g_EventName3;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE39();
    int m_nMode;
};
CPageE39* CreatePageE39(void* pOwner, CParentPanel* pParent) {
    return new CPageE39(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD40 : public CPageBase {
public:
    CPageD40(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD40();
};
class CPageE40 : public CPageD40 {
public:
    CPageE40(CPanel* p, void* o) : CPageD40(p, o) {
        m_pA = 0; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE40();
    void* m_pA;
};
CPageE40* CreatePageE40(void* pOwner, CParentPanel* pParent) {
    return new CPageE40(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD41 : public CPageBase {
public:
    CPageD41(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD41();
};
class CPageE41 : public CPageD41 {
public:
    CPageE41(CPanel* p, void* o) : CPageD41(p, o) {
        m_pA = 0; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE41();
    void* m_pA;
};
CPageE41* CreatePageE41(void* pOwner, CParentPanel* pParent) {
    return new CPageE41(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD42 : public CPageBase {
public:
    CPageD42(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD42();
};
class CPageE42 : public CPageD42 {
public:
    CPageE42(CPanel* p, void* o) : CPageD42(p, o) {
        m_pA = 0; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE42();
    void* m_pA;
};
CPageE42* CreatePageE42(void* pOwner, CParentPanel* pParent) {
    return new CPageE42(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD43 : public CPageBase {
public:
    CPageD43(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD43();
};
class CPageE43 : public CPageD43 {
public:
    CPageE43(CPanel* p, void* o) : CPageD43(p, o) {
        m_pA = 0; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler3 };
            CPanelEventName name = g_EventName3;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE43();
    void* m_pA;
};
CPageE43* CreatePageE43(void* pOwner, CParentPanel* pParent) {
    return new CPageE43(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD44 : public CPageBase {
public:
    CPageD44(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD44();
};
class CPageE44 : public CPageD44 {
public:
    CPageE44(CPanel* p, void* o) : CPageD44(p, o) {
        m_pA = 0; m_pB = 0; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE44();
    void* m_pA; void* m_pB;
};
CPageE44* CreatePageE44(void* pOwner, CParentPanel* pParent) {
    return new CPageE44(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD45 : public CPageBase {
public:
    CPageD45(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD45();
};
class CPageE45 : public CPageD45 {
public:
    CPageE45(CPanel* p, void* o) : CPageD45(p, o) {
        m_pA = 0; m_pB = 0; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE45();
    void* m_pA; void* m_pB;
};
CPageE45* CreatePageE45(void* pOwner, CParentPanel* pParent) {
    return new CPageE45(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD46 : public CPageBase {
public:
    CPageD46(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD46();
};
class CPageE46 : public CPageD46 {
public:
    CPageE46(CPanel* p, void* o) : CPageD46(p, o) {
        m_pA = 0; m_pB = 0; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE46();
    void* m_pA; void* m_pB;
};
CPageE46* CreatePageE46(void* pOwner, CParentPanel* pParent) {
    return new CPageE46(pParent ? pParent->GetPanel() : 0, pOwner);
}

class CPageD47 : public CPageBase {
public:
    CPageD47(CPanel* p, void* o) : CPageBase(p, o) { m_pPanel->SetMode(0); }
    virtual ~CPageD47();
};
class CPageE47 : public CPageD47 {
public:
    CPageE47(CPanel* p, void* o) : CPageD47(p, o) {
        m_pA = 0; m_pB = 0; 
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler0 };
            CPanelEventName name = g_EventName0;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler1 };
            CPanelEventName name = g_EventName1;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler2 };
            CPanelEventName name = g_EventName2;
            g_pEventManager->Register(&name, &delegate);
        }
        if (g_pEventManager) {
            CEventDelegate delegate = { this, PageHandler3 };
            CPanelEventName name = g_EventName3;
            g_pEventManager->Register(&name, &delegate);
        }
    }
    virtual ~CPageE47();
    void* m_pA; void* m_pB;
};
CPageE47* CreatePageE47(void* pOwner, CParentPanel* pParent) {
    return new CPageE47(pParent ? pParent->GetPanel() : 0, pOwner);
}
