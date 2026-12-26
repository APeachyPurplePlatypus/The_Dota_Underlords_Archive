// src: RTTI (.?AVCTextEntry@panorama@@; client.dll:0xb6d980, 203 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: helper, interface, and member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

class ITextEntryLocalizedResult {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual const char* GetText() = 0; // slot 3 (+0x18)
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Release() = 0; // slot 7 (+0x38)
};

class IUILocalization {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual ITextEntryLocalizedResult* CreateLocalizedResult(
        IUIPanel* pPanel, const char* pchText, int nFlags, int nArg1, int nArg2, bool bArg4, bool bArg5) = 0; // slot 3 (+0x18)
};

class CTextEntryString {
public:
    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pchStr); // src: client.dll:0xbf6550

    char* m_pString; // +0x00
};

class CTextEntry : public CPanel2D {
public:
    void ApplyLocalizedPlaceholder(); // src: client.dll:0xb6d980 (203 B)
    void SetDisplayText(const char* pchText); // src: client.dll:0xb71c50

    uint64_t m_nUnk20;               // +0x20
    uint64_t m_nUnk28;               // +0x28
    uint64_t m_nUnk30;               // +0x30
    uint64_t m_nUnk38;               // +0x38
    uint64_t m_nUnk40;               // +0x40
    uint64_t m_nUnk48;               // +0x48
    uint64_t m_nUnk50;               // +0x50
    uint64_t m_nUnk58;               // +0x58
    uint64_t m_nUnk60;               // +0x60
    uint64_t m_nUnk68;               // +0x68
    uint64_t m_nUnk70;               // +0x70
    uint64_t m_nUnk78;               // +0x78
    uint64_t m_nUnk80;               // +0x80
    uint64_t m_nUnk88;               // +0x88
    CTextEntryString m_strPending;   // +0x90
    uint32_t m_nUnk98;               // +0x98
    int32_t m_nFlags;                // +0x9c
};
static_assert(offsetof(CTextEntry, m_strPending) == 0x90, "m_strPending");
static_assert(offsetof(CTextEntry, m_nFlags) == 0x9c, "m_nFlags");

struct ScopedLocalizedResult {
    ITextEntryLocalizedResult* m_pResult;
    ~ScopedLocalizedResult() { m_pResult->Release(); }
};

void CTextEntry::ApplyLocalizedPlaceholder() {
    IUILocalization* pLoc = g_pUIEngine->UILocalize();
    ScopedLocalizedResult res{
        pLoc->CreateLocalizedResult(UIPanel(), m_strPending.Get(), m_nFlags, 1, 0, false, true)
    };
    SetDisplayText(res.m_pResult->GetText());
    m_strPending.Set("");
}

} // namespace panorama
