// flags: --profile valve --toolset 14.16 (14.0 does not match); chained function; secondary-base override with folded this-adjust
// src: RTTI CDebugger@panorama, FUN_b041c0
struct CPanel2D {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void* GetKey();
};
struct IDebuggerBase { virtual void d0(); CPanel2D* m_pRoot; void* unk10; void* unk18; };
struct IDebuggerSecond { virtual void s0(); virtual bool OnPanel(CPanel2D* pPanel); };
struct CDebugger : IDebuggerBase, IDebuggerSecond {
    void Select(CPanel2D* p, int n);
    virtual bool OnPanel(CPanel2D* pPanel);
};
bool CDebugger::OnPanel(CPanel2D* pPanel)
{
    CDebugger* pThis = this;
    if (pPanel) {
        CPanel2D* pRoot = m_pRoot;
        if (pPanel->GetKey() == pRoot->GetKey())
            return true;
    }
    pThis->Select(pPanel, 0);
    return true;
}
