#include "source2/client_ui_root.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/iuiwindow.h"
#include <math.h>

// src: guess - CUI_Root::FireGameEvent refreshes the display classes and horizontal scale.
void CUI_Root::HandleWatchedEvent()
{
    if (!this)
        return;

    auto* display = m_pPanel->GetParentWindow();
    auto* scaledDisplay = m_pPanel->GetParentWindow();
    const float logicalWidth = display->GetWindowWidth() / scaledDisplay->GetScaleFactor();

    auto* widthWindow = m_pPanel->GetParentWindow();
    auto* heightWindow = m_pPanel->GetParentWindow();
    const float aspect = float(widthWindow->GetWindowWidth()) / heightWindow->GetWindowHeight();
    constexpr float highResolutionWidth = 1920.0f;
    const bool highResolution = m_pPanel->GetParentWindow()->GetWindowWidth() > highResolutionWidth;
    m_pPanel->SetHasClass("HighResolutionDisplay", highResolution);

    struct AspectClass
    {
        float ratio;
        panorama::CPanoramaSymbol name;
    };
    const AspectClass classes[] = {
        {16.0f / 9, "AspectRatio16x9"},
        {17.0f / 9, "AspectRatio16x9"},
        {16.0f / 10, "AspectRatio16x10"},
        {4.0f / 3, "AspectRatio4x3"},
        {21.0f / 9, "AspectRatio21x9"},
    };

    const AspectClass* closest = nullptr;
    float bestDistance = 0;
    float narrowest = 10.0f;
    for (const auto& entry : classes)
    {
        const float distance = fabsf(entry.ratio - aspect);
        if (!closest || distance < bestDistance)
        {
            closest = &entry;
            bestDistance = distance;
        }
        narrowest = entry.ratio < narrowest ? entry.ratio : narrowest;
    }

    const panorama::CPanoramaSymbol* activeClass = nullptr;
    for (const auto& entry : classes)
    {
        if (activeClass && *activeClass == entry.name)
            continue;
        m_pPanel->SetHasClass(entry.name, closest == &entry);
        if (closest == &entry)
            activeClass = &entry.name;
    }

    panorama::PanelVec3_t scale{1.0f, 1.0f, 1.0f};
    if (aspect < narrowest)
        scale.x = aspect / narrowest;
    m_pPanel->AccessIUIStyleDirty()->SetScale(scale);
}
