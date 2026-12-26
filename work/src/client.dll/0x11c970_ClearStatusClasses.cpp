// src: guess - remove three status classes from panel (client.dll:0x11c970)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/panel2d.h"
#include "source2/panorama/iuipanel.h"

// src: guess - client.dll:0xaff520 lazy CPanoramaSymbol initializer
extern panorama::CPanoramaSymbol* InitLazySymbol_aff520(panorama::CPanoramaSymbol* pSym);

// src: guess - global lazy CPanoramaSymbol wrapper matching client.dll:0xaff520 pattern
struct LazyPanoramaSymbol {
    panorama::CPanoramaSymbol m_Sym;
    uint16_t m_nReserved;

    inline const panorama::CPanoramaSymbol& Get() {
        return (m_Sym.m_nId != 0xffff) ? m_Sym : *InitLazySymbol_aff520(&m_Sym);
    }
};

extern LazyPanoramaSymbol g_sym_11455e8;
extern LazyPanoramaSymbol g_sym_1145678;
extern LazyPanoramaSymbol g_sym_114567c;

// src: guess - panel controller holding IUIPanel* at +0x08
class CStatusPanel_11c970 {
public:
    virtual ~CStatusPanel_11c970() = default;
    panorama::IUIPanel* m_pPanel; // +0x08

    bool ClearStatusClasses();
};

bool CStatusPanel_11c970::ClearStatusClasses() {
    m_pPanel->RemoveClass(g_sym_11455e8.Get());
    m_pPanel->RemoveClass(g_sym_1145678.Get());
    m_pPanel->RemoveClass(g_sym_114567c.Get());
    return true;
}
