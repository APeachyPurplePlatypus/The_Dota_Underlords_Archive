// src: RTTI DACCarousel, client.dll vtable 0xd0fd38
#include "include/p3_dac_ui_factory_panels.h"
#include "source2/panorama_panel2d.h"
#include "source2/panorama/button.h"
#include "include/dac_carousel_events.h"
#include <float.h>

using namespace panorama;

extern CPanoramaSymbol g_PanelType_Label; // src: str "Label" registered at client.dll:0x0656c0

void DACCarousel::OnInitializedFromLayout()
{
    if (!m_bConstructed)
        return;

    // Detach the layout children before inserting the controls to preserve their order.
    CUtlVector<CPanel2D*> options;
    while (GetChildCount() > 0) {
        CPanel2D* option = GetChild(0);
        option->SetParent(nullptr);
        options.AddToTail(option);
    }

    CButton* left = new CButton(this, "LeftButton");
    left->AddClass("DACCarouselButton");
    m_pCarousel = new CCarousel(this, "Carousel");
    static_cast<CCarousel*>(m_pCarousel)->SetWrap(true);
    CButton* right = new CButton(this, "RightButton");
    right->AddClass("DACCarouselButton");

    left->SetOnActivate(DACCarouselMoveLeft::MakeEvent(this, 1));
    right->SetOnActivate(DACCarouselMoveRight::MakeEvent(this, 1));

    for (int i = 0; i < options.Count(); ++i) {
        CPanel2D* option = options[i];
        option->SetParent(m_pCarousel ? m_pCarousel->UIPanel() : nullptr);
        option->m_pPanel->SetSelectionPosition(FLT_MAX, FLT_MAX);
        option->m_pPanel->SetTabIndex(FLT_MAX);
        option->AddClass("OptionPanel");
        const CPanoramaSymbol labelType = g_PanelType_Label;
        if (option->GetPanelType() == labelType) {
            option->m_pPanel->SetAcceptsFocus(true);
            static_cast<CLabel*>(option)->m_bAllowTextSelection = false;
        }
        if (!static_cast<CCarousel*>(m_pCarousel)->m_pFocusedChild.Get())
            static_cast<CCarousel*>(m_pCarousel)->SetFocusedChild(option);
    }
}
