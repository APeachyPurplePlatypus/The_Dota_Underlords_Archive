// src: RTTI (.?AVCDropDown@panorama@@, vtable client.dll:0xccffd0, client.dll:0xb5e2a0, 168 B)
// guess: member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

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
    bool operator==(const CPanelHandle& rhs) const {
        return m_nIndex == rhs.m_nIndex && m_nSerial == rhs.m_nSerial;
    }
    bool operator!=(const CPanelHandle& rhs) const {
        return !(*this == rhs);
    }
};
#pragma pack(pop)
extern CPanelHandle g_InvalidPanelHandle; // src: client.dll:0x1052a50

struct CUtlString {
    char* m_pString;

    void FreeMemoryBlock(); // src: client.dll:0xaf4d00
    ~CUtlString() {
        if (m_pString)
            FreeMemoryBlock();
    }
};

namespace panorama {

class IUIPanel {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual IUIPanel* GetPanel(); // +0x38
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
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
    virtual void v56();
    virtual void DeleteAsync(int nMode); // +0x1c8
};

class CPanel2D;

struct IUIEngine {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual CPanel2D* GetPanelFromHandle(const CPanelHandle& hPanel); // +0x118
};
extern IUIEngine* g_pUIEngine; // src: client.dll:0x1121670

class CPanel2D {
public:
    virtual ~CPanel2D(); // src: client.dll:0xaf5df0
    virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual IUIPanel* GetPanel(); // +0x38

    IUIPanel* m_pUIPanel;  // +0x08
    CPanelHandle m_hPanel; // +0x10
    uint64_t m_nUnk18;     // +0x18
};

class CDropDown : public CPanel2D {
public:
    CPanelHandle m_hMenu;   // +0x20
    uint64_t m_nUnk28;      // +0x28
    uint64_t m_nUnk30;      // +0x30
    CUtlString m_sStr38;    // +0x38
    CUtlString m_sStr40;    // +0x40

    ~CDropDown() override;
};
static_assert(offsetof(CDropDown, m_hMenu) == 0x20, "m_hMenu");
static_assert(offsetof(CDropDown, m_sStr38) == 0x38, "m_sStr38");
static_assert(offsetof(CDropDown, m_sStr40) == 0x40, "m_sStr40");

CDropDown::~CDropDown() {
    if (m_hMenu != g_InvalidPanelHandle && g_pUIEngine) {
        CPanel2D* pPanel = g_pUIEngine->GetPanelFromHandle(m_hMenu);
        if (pPanel) {
            IUIPanel* pUI = pPanel->GetPanel();
            if (pUI) {
                pUI->DeleteAsync(1);
                m_hMenu = g_InvalidPanelHandle;
            }
        } else {
            m_hMenu = g_InvalidPanelHandle;
        }
    }
}

} // namespace panorama
