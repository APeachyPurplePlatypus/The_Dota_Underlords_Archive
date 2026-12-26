// src: disasm (server.dll:0x8dfa80, 47 B)
#include <cstdint>

struct SystemInfo_8dfa80 {
    uint8_t m_bVal0;
    bool m_bEnabled;
    uint8_t m_aRest[0x3e];
};

class ISystemMgr_8dfa80 {
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void GetInfo(SystemInfo_8dfa80* pOut); // slot 56 (+0x1c0)
};

extern ISystemMgr_8dfa80* g_pSystemMgr_8dfa80;

bool CheckSystemFlag() {
    if (!g_pSystemMgr_8dfa80) {
        return false;
    }
    SystemInfo_8dfa80 info;
    g_pSystemMgr_8dfa80->GetInfo(&info);
    return info.m_bEnabled;
}
