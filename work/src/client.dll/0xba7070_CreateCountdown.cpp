// src: RTTI (.?AVCCountdown@panorama@@ in client.dll), str "countdown_time"
// Reconstructed panorama::CreateCountdown (client.dll:0xba7070, 395 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"
#include "source2/tier1/utlstring.h"

namespace panorama {

extern CPanoramaSymbol g_symCountdown;       // src: client.dll:0x104d2b0
extern CPanoramaSymbol g_symCountdownEventA; // src: client.dll:0x104c1e8
extern CPanoramaSymbol g_symCountdownEventB; // src: client.dll:0x104d2b4

bool OnCountdownEventA(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xba7200
bool OnCountdownEventB(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xba7210

class CCountdown : public CPanel2D {
public:
    CCountdown(CPanel2D* pParent, const char* pchPanelID)
        : CPanel2D(pParent, pchPanelID),
          m_pField20(nullptr),
          m_pField28(nullptr),
          m_flDuration(1.0f),
          m_strDialogVar() {
        m_strDialogVar.Set("countdown_time");
        m_nState = 0;
        m_pPanel->RegisterForReadyEvents(true);
        if (!UIEngine()->HaveEventHandlersRegisteredForType(g_symCountdown)) {
            if (UIEngine()) {
                UIEngine()->RegisterPanelTypeEventHandler(
                    g_symCountdownEventA, g_symCountdown, UtlMakeDelegate(&OnCountdownEventA), false);
            }
            if (UIEngine()) {
                UIEngine()->RegisterPanelTypeEventHandler(
                    g_symCountdownEventB, g_symCountdown, UtlMakeDelegate(&OnCountdownEventB), false);
            }
        }
    }

    ~CCountdown() override {}

    void* m_pField20;                // +0x20
    void* m_pField28;                // +0x28
    float m_flDuration;              // +0x30
    CUtlString m_strDialogVar;       // +0x38
    int32_t m_nState;                // +0x40
};
static_assert(sizeof(CCountdown) == 0x48, "CCountdown size");

// src: guess - factory function for panorama::CCountdown
CCountdown* CreateCountdown(const char* pchPanelID, IUIPanel* pParent) {
    return new CCountdown(
        pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr,
        pchPanelID);
}

} // namespace panorama
