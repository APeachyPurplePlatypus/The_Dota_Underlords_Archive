// src: RTTI (.?AVCPanel2D@panorama@@ in client.dll)
//      str ("ChallengeTitleText", "IsRecommended" in callee client.dll:0x117ef0)
//      client.dll:0x0bdbd0 (40 B) - challenge panel data binding callback

#include <stddef.h>
#include "source2/panorama/panel2d.h"

// src: guess - 24-byte challenge panel binding descriptor copied at +0x20 in client.dll:0x0bdbd0
struct ChallengePanelBinding_t {
    const void* m_pEventDef;
    const void* m_pChallengeDef;
    bool m_bRecommended;
};
static_assert(sizeof(ChallengePanelBinding_t) == 24, "ChallengePanelBinding_t size");

// src: guess - Panorama challenge panel owning m_Binding at +0x20 and refresh at client.dll:0x117ef0
class CDACChallengePanel : public panorama::CPanel2D {
public:
    ChallengePanelBinding_t m_Binding;
    void RefreshChallengePanel(); // src: client.dll:0x117ef0; guess: name
};

// src: guess - callback binding challenge data onto a panel and refreshing it (client.dll:0x0bdbd0)
class CChallengePanelBinder {
public:
    virtual ~CChallengePanelBinder() = default;
    ChallengePanelBinding_t m_Binding;

    bool ApplyChallengeBinding(CDACChallengePanel* const& pPanel) {
        CDACChallengePanel* pTarget = pPanel;
        pTarget->m_Binding = m_Binding;
        pTarget->RefreshChallengePanel();
        return true;
    }
};

// Force out-of-line emission for verification
bool (CChallengePanelBinder::*g_pfnApplyChallengeBinding)(CDACChallengePanel* const&) =
    &CChallengePanelBinder::ApplyChallengeBinding;
