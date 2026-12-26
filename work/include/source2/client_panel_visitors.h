#pragma once
// Panel tree walkers of client.dll and the typed filters the game UI builds on them.
// src: RTTI .?AV?$_Func_impl_no_alloc@V<lambda_...>@@_NPEAVCPanel2D@panorama@@@std@@ (visitor signature bool(CPanel2D*)) and
//      .?AV?$_Func_impl_no_alloc@V<lambda_...>@@_NPEAVCDAC_UI_AchievementPanel@@@std@@ (typed visitor signature).
// guess: every function name in this header.
#include <functional>
#include "panorama_panel2d.h"

typedef std::function<bool(panorama::CPanel2D*)> PanelVisitor_t;

// Both stop and return false as soon as the visitor returns false.
bool ForEachChildPanel(panorama::CPanel2D* pPanel, PanelVisitor_t fnVisit);      // src: client.dll:0xafb650
bool ForEachDescendantPanel(panorama::CPanel2D* pPanel, PanelVisitor_t fnVisit); // src: client.dll:0xafb720 (parents first)

// Visits the panels whose panel type is that of TPanel; the others are passed over.
template <class TPanel>
inline PanelVisitor_t VisitPanelsOfType(const std::function<bool(TPanel*)>& fnVisit)
{
    return [&fnVisit](panorama::CPanel2D* pPanel) {
        if (pPanel->GetPanelType() != TPanel::GetStaticPanelType())
            return true;
        return fnVisit(static_cast<TPanel*>(pPanel));
    };
}

// Expanded in client.dll:0x09f8a0.
template <class TPanel>
inline bool ForEachDescendantOfType(panorama::CPanel2D* pPanel, const std::function<bool(TPanel*)>& fnVisit)
{
    return ForEachDescendantPanel(pPanel, VisitPanelsOfType<TPanel>(fnVisit));
}
