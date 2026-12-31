#pragma once
// panorama::CDelayLoadList (panorama.lib inside client.dll).
// src: RTTI .?AVCDelayLoadList@panorama@@ (vtable client.dll:0xcd08a0); layout from the constructor client.dll:0xb613a0 and
//      the destructor 0xb615f0 (sizeof 0xa8). Moved here from 0xb613a0_CDelayLoadList_Ctor.cpp.
#include <functional>

#include "iuipanel.h"
#include "panel2d.h"

namespace panorama {

struct DelayLoadMetric {
    DelayLoadMetric() : m_nValue(0x800000), m_nUnit(0) {}
    union {
        int32_t m_nValue; // 0x800000 sentinel (guess)
        float m_flValue;
    };
    int32_t m_nUnit;
};

// guess: names. The items of the last content request (client.dll:0xb62230 compares and stores both numbers).
struct DelayLoadRange_t {
    int32_t m_nFirst;
    int32_t m_nLast;
};

class CDelayLoadList : public CPanel2D {
public:
    CDelayLoadList(CPanel2D* pParent, const char* pchPanelID);
    ~CDelayLoadList() override;

    void OnVisibleRectChanged(const PanelRect_t& rect) override; // slot 4: client.dll:0xb63330
    void Unk_05() override; // slot 5: client.dll:0xb63930 (placeholder name of panel2d.h; empties the list)
    void OnContentSizeTraverse(float* pflWidth, float* pflHeight, float flMaxWidth, float flMaxHeight, bool bFinalDimensions) override; // slot 6: client.dll:0xb62a60
    void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override; // slot 7: client.dll:0xb62ec0

    // src: client.dll:0xb619a0 guess: name
    void GetVisibleRange(const PanelRect_t& rect, float flContainerWidth, float flContainerHeight, int* pnFirst, int* pnCount);
    // src: client.dll:0xb628c0 guess: name
    float GetGroupMargin(float flContainerWidth, float flContainerHeight);

    void ScrollToItem(int nIndex, ScrollBehavior_t eBehavior, bool bImmediate);
    void GetItemSize(float flWidth, float flHeight, float* pItemWidth, float* pItemHeight); // client.dll:0xb62780

    static bool OnEventA(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0x0f4920
    bool OnReload(const CPanelPtr<IUIPanel>& pPanel);    // src: client.dll:0xb626f0 guess: name
    static bool OnEventB(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb626f0
    bool OnLoadVisiblePanels(uint32_t nRequestID, int nFirst, int nCount); // src: client.dll:0xb62230; guess: name
    static bool OnEventC(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb62230
    static bool OnEventD(IUIPanel* pPanel, void* pEvent); // src: guess - client.dll:0xb626c0

    CPanel2D* m_pContent;                // +0x20
    int32_t m_nField28;                  // +0x28
    DelayLoadMetric m_Metric2C;          // +0x2c
    DelayLoadMetric m_Metric34;          // +0x34
    int32_t m_nField3C;                  // +0x3c
    DelayLoadMetric m_Metric40;          // +0x40
    bool m_bField48;                     // +0x48
    std::function<CPanel2D*(CDelayLoadList*, int, CPanel2D*)> m_fnUpdate; // +0x50 (0x40 B; matches dtor 0xb615f0 and call site 0xb6255b)
    DelayLoadRange_t m_LastRange;        // +0x90 guess: name
    void* m_pOwned;                      // +0x98
    int32_t m_nRequestID;                // +0xa0 guess: name (0xb62230 drops a request with an old number)
};
static_assert(offsetof(CDelayLoadList, m_fnUpdate) == 0x50, "m_fnUpdate");
static_assert(offsetof(CDelayLoadList, m_pOwned) == 0x98, "m_pOwned");
static_assert(sizeof(CDelayLoadList) == 0xa8, "CDelayLoadList size");

} // namespace panorama
