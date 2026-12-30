#pragma once
// panorama::CMagnifingScrollList (client.dll): a scroll list that creates only the visible panels of its items.
// src: RTTI .?AVCMagnifingScrollList@panorama@@ (base CPanel2D); layout from the constructor client.dll:0x0f2e00 (sizeof 0xd0)
#include <functional>
#include <stddef.h>
#include <stdint.h>

#include "panorama/delay_load_list.h"
#include "panorama/iuipanel.h"
#include "panorama/iuipanelstyle.h"
#include "panorama/panel2d.h"
#include "panorama_style_border.h"
#include "tier1/utlvector.h"

namespace panorama {

class CMagnifingScrollList : public CPanel2D {
public:
    // guess: name and parameters (the list, the index of the item, a panel to use again)
    typedef std::function<CPanel2D*(CPanel2D*, int, CPanel2D*)> CreatePanelFunction_t;

    CMagnifingScrollList(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x0f2e00
    ~CMagnifingScrollList() override;                                // src: client.dll:0x0f30b0

    void OnVisibleRectChanged(const PanelRect_t& rect) override;                             // slot 4: client.dll:0xf39d0
    void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override;                 // slot 7: client.dll:0xf3f70
    bool BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) override;    // slot 25: client.dll:0xf42f0

    // guess: names of the methods.
    void MeasureContent(float* pOutW, float* pOutH, float flAvailW, float flAvailH, bool bFinal); // src: client.dll:0xf38b0
    void SetCreatePanelFunction(CreatePanelFunction_t fnCreatePanel); // src: client.dll:0xf3200
    void ClearList(bool bRecycleChildren);               // src: client.dll:0x0f3550
    // The items that a rectangle of the content shows. The width and the height are not used.
    void GetVisibleRange(const PanelRect_t& rect, float flWidth, float flHeight, int* pnFirst, int* pnCount); // src: client.dll:0xf3bb0
    void ResetChildren();                                // src: client.dll:0xf3b70
    bool OnReload(const CPanelPtr<IUIPanel>& pPanel);    // src: client.dll:0xf4940 (the second panel event of the constructor)
    // Scrolls to the item with this index in the whole list.
    void ScrollToItem(int nItem, ScrollBehavior_t eBehavior, bool bImmediate); // src: client.dll:0xf3690

    CPanel2D* m_pCachedPanels;                       // +0x20 guess: name (0xf3550 moves unused panels there)
    int32_t m_nItemCount;                            // +0x28 guess: name
    CStyleLength m_SpacerSize;                       // +0x2c src: attribute "spacersize" (0xf42f0)
    bool m_bCacheUnusedPanels;                       // +0x34 guess: name
    CreatePanelFunction_t m_fnCreatePanel;           // +0x38 guess: name
    DelayLoadRange_t m_VisibleRange;                 // +0x78 guess: name; the first loaded item and the number of loaded items
    IUIEvent* m_pPendingScrollEvent;                 // +0x80 guess: name (ScrollToDelayLoadListItem, kept until the list has a layout)
    int32_t m_nRequestID;                            // +0x88 guess: name
    CUtlVector<PanelRect_t> m_vecItemRects;          // +0x90 guess: name
    PanelRect_t m_ContentRect;                       // +0xa8 guess: name
    CUtlVector<PanelRect_t> m_vecBounds;             // +0xb8 guess: name
};
static_assert(offsetof(CMagnifingScrollList, m_nItemCount) == 0x28, "CMagnifingScrollList::m_nItemCount");
static_assert(offsetof(CMagnifingScrollList, m_fnCreatePanel) == 0x38, "CMagnifingScrollList::m_fnCreatePanel");
static_assert(offsetof(CMagnifingScrollList, m_VisibleRange) == 0x78, "CMagnifingScrollList::m_VisibleRange");
static_assert(offsetof(CMagnifingScrollList, m_nRequestID) == 0x88, "CMagnifingScrollList::m_nRequestID");
static_assert(offsetof(CMagnifingScrollList, m_vecItemRects) == 0x90, "CMagnifingScrollList::m_vecItemRects");
static_assert(offsetof(CMagnifingScrollList, m_vecBounds) == 0xb8, "CMagnifingScrollList::m_vecBounds");
static_assert(sizeof(CMagnifingScrollList) == 0xd0, "CMagnifingScrollList size");

} // namespace panorama
