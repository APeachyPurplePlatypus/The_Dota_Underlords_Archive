// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
// src: callers and IUIPanel slot 311 (client.dll:0xaf8bbc). guess: the method name.
#include "source2/panorama_panel2d.h"
#include "source2/tier1/utlvector.h"

namespace panorama {

// client.dll:0xaf8b80
void CPanel2D::FindChildrenWithClassTraverse(CPanoramaSymbol symClass, CUtlVector<CPanel2D*>& vecOut) {
    CUtlVector<IUIPanel*> vecPanels;
    m_pPanel->FindChildrenWithClassTraverse(symClass, vecPanels);
    for (int i = 0; i < vecPanels.Count(); ++i)
        vecOut.AddToTail(ToPanel2D(vecPanels[i]));
}

} // namespace panorama
