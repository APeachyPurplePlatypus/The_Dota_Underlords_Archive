// src: RTTI .?AVCDAC_UI_Randomized_Children@@ (client.dll:0x1e1350, 234 B).
//      imp:vstdlib.dll!??0CUniformRandomStream@@QEAA@XZ;
//      Panel factory with inlined ctor (reuses panorama/iuiengine.h).
// guess: free-function name CreatePanel_CDAC_UI_Randomized_Children, event/handler/global names.

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"
#include "../../include/source2/panorama/iuiengine.h"

using namespace panorama;

class __declspec(dllimport) CUniformRandomStream {
public:
    CUniformRandomStream();
    virtual void SetSeed(int iSeed);

    uint64_t m_aState[(0xa0 - 0x08) / 8];
};
static_assert(sizeof(CUniformRandomStream) == 0xa0, "CUniformRandomStream size");

struct CClientTimeSeed {
    uint64_t m_aPrefix[0x58 / 8];
    uint64_t m_nSeed; // +0x58
};
extern CClientTimeSeed* g_pClientTimeSeed; // client.dll:0x115a338
extern CPanoramaSymbol g_symRandomizedChildrenEvent; // client.dll:0x10a9324

class CDAC_UI_Randomized_Children : public CPanel2D {
public:
    CDAC_UI_Randomized_Children(CPanel2D* pParent, const char* pchPanelID)
        : CPanel2D(pParent, pchPanelID) {
        if (g_pUIEngine) {
            g_pUIEngine->RegisterEventHandler(
                g_symRandomizedChildrenEvent,
                static_cast<IUIPanelClient*>(this),
                UtlMakeDelegate(this, &CDAC_UI_Randomized_Children::OnEvent));
        }
        m_RandomStream.SetSeed(g_pClientTimeSeed ? g_pClientTimeSeed->m_nSeed : 0);
    }

    bool OnEvent(); // src: client.dll:0x1e1730

    CUniformRandomStream m_RandomStream; // +0x20..+0xc0
};
static_assert(sizeof(CDAC_UI_Randomized_Children) == 0xc0, "CDAC_UI_Randomized_Children size");

// client.dll:0x1e1350
CPanel2D* CreatePanel_CDAC_UI_Randomized_Children(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_Randomized_Children(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
