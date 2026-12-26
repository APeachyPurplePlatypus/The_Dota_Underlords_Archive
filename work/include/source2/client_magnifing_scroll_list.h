#pragma once
// src: RTTI (.?AVCMagnifingScrollList@panorama@@ in client.dll:0xf38b0, 0xf3b70)
// Canonical Source 2 panorama::CMagnifingScrollList header (client.dll).

#include <stddef.h>
#include <stdint.h>

namespace panorama {

class IUIPanel;
template <class T> class CPanelPtr;

class IMagnifingScrollStyle {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90();
    virtual void GetPadding(float flAvailW, float flAvailH, bool bFinal,
                            float* pLeft, float* pTop, float* pRight, float* pBottom); // slot 91 (+0x2d8)
};

class IMagnifingScrollPanel {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51();
    virtual void InvalidateLayout(); // slot 52 (+0x1a0)
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57();
    virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual IMagnifingScrollStyle* GetStyle(); // slot 68 (+0x220)
    virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73();
    virtual void v74(); virtual void v75();
    virtual void MeasureChildren(float* pOutW, float* pOutH, float flAvailW, float flAvailH, bool bFinal); // slot 76 (+0x260)
};

struct MagnifingItemBounds_t {
    float x;
    float y;
    float w;
    float h;
};
static_assert(sizeof(MagnifingItemBounds_t) == 16, "MagnifingItemBounds_t size");

class CMagnifingScrollListBase {
public:
    virtual void v00();

    IMagnifingScrollPanel* m_pPanel; // +0x08
    uint8_t m_Opaque10[0x10];        // +0x10..+0x20 // RULE-EXCEPTION: filler-member, opaque CPanel2D handle/style tail
};
static_assert(sizeof(CMagnifingScrollListBase) == 0x20, "CMagnifingScrollListBase size");

extern void MagnifingScrollList_ClearChildrenBase(CMagnifingScrollListBase* pPanel, bool bFlag); // src: client.dll:0xaff0b0

class CMagnifingScrollList : public CMagnifingScrollListBase {
public:
    uint64_t m_nReserved20;          // +0x20
    int32_t m_nChildCount;           // +0x28
    uint8_t m_Opaque2C[0x4c];        // +0x2c..+0x78 // RULE-EXCEPTION: filler-member, opaque CMagnifingScrollList scroll state before m_pActiveChild (+0x78)
    int32_t m_nActiveIndexA;         // +0x78
    int32_t m_nActiveIndexB;         // +0x7c
    uint64_t m_nReserved80;          // +0x80
    int32_t m_nLayoutGeneration;     // +0x88
    uint8_t m_Opaque8C[0x2c];        // +0x8c..+0xb8 // RULE-EXCEPTION: filler-member, opaque CMagnifingScrollList layout fields before m_nBoundsCount (+0xb8)
    int32_t m_nBoundsCount;          // +0xb8
    uint32_t m_nAlignBC;             // +0xbc
    MagnifingItemBounds_t* m_pBounds;// +0xc0

    void MeasureContent(float* pOutW, float* pOutH, float flAvailW, float flAvailH, bool bFinal);
    void ResetChildren();
    // guess: name. The handler of the second panel event of the constructor (client.dll:0xf2e00): the same steps as ResetChildren.
    bool OnReload(const CPanelPtr<IUIPanel>& pPanel); // src: client.dll:0xf4940
    // guess: names. Scrolls to the child panel with this index in the whole list (the list loads only the visible ones).
    bool ScrollToChild(int nChild, uint8_t nScrollBehavior, bool bInstant); // src: client.dll:0xf3690 (reads one byte of the ScrollBehavior_t)
};
static_assert(offsetof(CMagnifingScrollList, m_nChildCount) == 0x28, "CMagnifingScrollList::m_nChildCount");
static_assert(offsetof(CMagnifingScrollList, m_nActiveIndexA) == 0x78, "CMagnifingScrollList::m_nActiveIndexA");
static_assert(offsetof(CMagnifingScrollList, m_nLayoutGeneration) == 0x88, "CMagnifingScrollList::m_nLayoutGeneration");
static_assert(offsetof(CMagnifingScrollList, m_pBounds) == 0xc0, "CMagnifingScrollList::m_pBounds");

} // namespace panorama
