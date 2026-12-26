// src: RTTI (.?AVCNumberEntry@panorama@@, vtable client.dll:0xcd9ea8, dtor client.dll:0xba5c50, 130 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: member names, symbol name, and handler name.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_SymNumberEntryEvent; // src: client.dll:0x104ceec

class CNumberEntryBase : public CPanel2D {
public:
    CNumberEntryBase(CPanel2D* pParent, const char* pchID);
    virtual ~CNumberEntryBase(); // src: client.dll:0xaf5df0
};

class CNumberEntry : public CNumberEntryBase {
public:
    CNumberEntry(CPanel2D* pParent, const char* pchID) : CNumberEntryBase(pParent, pchID) {}

    void OnTextEntryChanged(); // src: client.dll:0xba6510

    ~CNumberEntry() override {
        if (g_pUIEngine) {
            g_pUIEngine->UnregisterEventHandler(
                g_SymNumberEntryEvent,
                m_pTextEntry,
                UtlMakeDelegate(this, &CNumberEntry::OnTextEntryChanged));
        }
    }

    static void* operator new(size_t nSize);

    IUIPanelClient* m_pTextEntry; // +0x20
    uint64_t m_nUnk28;            // +0x28
    uint64_t m_nUnk30;            // +0x30
    uint64_t m_nUnk38;            // +0x38
    uint64_t m_nUnk40;            // +0x40
    uint64_t m_nUnk48;            // +0x48
};
static_assert(offsetof(CNumberEntry, m_pTextEntry) == 0x20, "CNumberEntry::m_pTextEntry");
static_assert(sizeof(CNumberEntry) == 0x50, "CNumberEntry size");

CNumberEntry* CreateNumberEntry(CPanel2D* pParent, const char* pchID) {
    return new CNumberEntry(pParent, pchID);
}

} // namespace panorama
