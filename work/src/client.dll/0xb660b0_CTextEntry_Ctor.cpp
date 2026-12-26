// src: RTTI (.?AVCTextEntry@panorama@@ in client.dll)
// Reconstructed panorama::CTextEntry::CTextEntry (client.dll:0xb660b0, 433 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/panel2d.h"
#include "source2/tier1/utldelegate.h"
#include "source2/tier1/utlvector.h"

// src: RTTI (.?AVIIMEUIObject@@, .?AVIIMEUITextField@@ at global scope)
class IIMEUIObject {
public:
    virtual ~IIMEUIObject();
};

class IIMEUITextField : public IIMEUIObject {
public:
    ~IIMEUITextField() override;
};

namespace panorama {

struct TextEntryString {
    char* m_pString;

    void FreeMemoryBlock(); // src: client.dll:0xaf4d00

    ~TextEntryString() {
        if (m_pString) {
            FreeMemoryBlock();
        }
    }
};

struct TextEntryConfig {
    TextEntryConfig(); // src: client.dll:0xbb3ea0

    int32_t m_nType;
    TextEntryString m_sField08;
    TextEntryString m_sField10;
    TextEntryString m_sField18;
    TextEntryString m_sField20;
    TextEntryString m_sField28;
    TextEntryString m_sField30;
};
static_assert(sizeof(TextEntryConfig) == 0x38, "TextEntryConfig size");

struct TextEntryDelegate : public ::CUtlAbstractDelegate {
    template <class T>
    TextEntryDelegate(T* pThis, void (T::*pfn)()) {
        m_pthis = ::utldelegate::SimplifyMemFunc<sizeof(pfn)>::Convert(pThis, pfn, m_pFunction);
    }
};

struct TextEntryEventBinding {
    TextEntryEventBinding(const ::CUtlAbstractDelegate& del); // src: client.dll:0xb63a70

    void* m_pField00;
    int32_t m_nField08;
    void* m_pObject;
    void* m_pMethod;
    void* m_pField20;
};
static_assert(sizeof(TextEntryEventBinding) == 0x28, "TextEntryEventBinding size");

class ITextInputControl {
public:
    virtual ~ITextInputControl();
};

class CTextEntry : public CPanel2D, public ITextInputControl, public ::IIMEUITextField {
public:
    CTextEntry(CPanel2D* pParent, const char* pszId);

    void InitTextEntry(CPanel2D* pParent, const char* pszId, const TextEntryConfig& cfg); // src: client.dll:0xb676c0
    void* GetThisPointer(); // src: client.dll:0x074420
    void OnTextEntryEvent(); // src: client.dll:0xb6f790

    void* m_pState30;                            // +0x30
    void* m_pState38;                            // +0x38
    void* m_pState40;                            // +0x40
    void* m_pState48;                            // +0x48
    void* m_pState50;                            // +0x50
    void* m_pState58;                            // +0x58
    CUtlVector<void*> m_vecState60;              // +0x60
    CUtlVector<void*> m_vecState78;              // +0x78
    void* m_pState90;                            // +0x90
    void* m_pState98;                            // +0x98
    void* m_pStateA0;                            // +0xa0
    void* m_pStateA8;                            // +0xa8
    void* m_pStateB0;                            // +0xb0
    void* m_pStateB8;                            // +0xb8
    void* m_pStateC0;                            // +0xc0
    void* m_pStateC8;                            // +0xc8
    CPanelPtr<IUIPanel> m_hPanelD0;              // +0xd0
    CUtlVector<void*> m_vecStateD8;              // +0xd8
    TextEntryConfig m_DefaultConfig;             // +0xf0
    void* m_pState128;                           // +0x128
    CUtlVector<void*> m_vecState130;             // +0x130
    CUtlVector<void*> m_vecState148;             // +0x148
    void* m_pState160;                           // +0x160
    void* m_pState168;                           // +0x168
    void* m_pState170;                           // +0x170
    TextEntryEventBinding m_EventBinding;        // +0x178
    CPanelPtr<IUIPanel> m_hPanel1A0;             // +0x1a0
    int32_t m_nState1A8;                         // +0x1a8
    CUtlVector<uint32_t> m_vecIMEComposition;    // +0x1b0
    int32_t m_nIMECursor;                        // +0x1c8
    int32_t m_nIMEStart;                         // +0x1cc
    int32_t m_nIMEEnd;                           // +0x1d0
    int32_t m_nField1D4;                         // +0x1d4
    CPanelPtr<IUIPanel> m_hIMEControls;          // +0x1d8
};

static_assert(offsetof(CTextEntry, m_vecState60) == 0x60, "m_vecState60");
static_assert(offsetof(CTextEntry, m_vecState78) == 0x78, "m_vecState78");
static_assert(offsetof(CTextEntry, m_hPanelD0) == 0xd0, "m_hPanelD0");
static_assert(offsetof(CTextEntry, m_vecStateD8) == 0xd8, "m_vecStateD8");
static_assert(offsetof(CTextEntry, m_DefaultConfig) == 0xf0, "m_DefaultConfig");
static_assert(offsetof(CTextEntry, m_vecState130) == 0x130, "m_vecState130");
static_assert(offsetof(CTextEntry, m_vecState148) == 0x148, "m_vecState148");
static_assert(offsetof(CTextEntry, m_EventBinding) == 0x178, "m_EventBinding");
static_assert(offsetof(CTextEntry, m_hPanel1A0) == 0x1a0, "m_hPanel1A0");
static_assert(offsetof(CTextEntry, m_vecIMEComposition) == 0x1b0, "m_vecIMEComposition");
static_assert(offsetof(CTextEntry, m_hIMEControls) == 0x1d8, "m_hIMEControls");

// client.dll:0xb660b0 (433 B)
CTextEntry::CTextEntry(CPanel2D* pParent, const char* pszId)
    : CPanel2D(pParent, pszId),
      m_pState90(nullptr),
      m_EventBinding(TextEntryDelegate(this, &CTextEntry::OnTextEntryEvent)) {
    InitTextEntry(pParent, pszId, TextEntryConfig());
}

} // namespace panorama
