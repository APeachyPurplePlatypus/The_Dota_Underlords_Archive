// Reconstructed Source 2 client.dll panorama navigation/layout/image-strip batch 22b (gem-w1, r16)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

// =============================================================================
// 1-2. Focus list next/prev visible item navigation
//   client.dll:0xb18fd0 (291 B, 2 twins); client.dll:0xb19400 (264 B, 7 twins)
// =============================================================================
class IVisiblePanelB22b {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual bool IsVisible() = 0; // slot 30 (+0xf0)
};

struct SChildPanelNodeB22b {
    void* m_pVTable;
    IVisiblePanelB22b* m_pPanel; // +0x08
};

class IChildWrapperB22b {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual SChildPanelNodeB22b* GetInner() = 0; // slot 7 (+0x38)
};

class IChildContainerB22b {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual int32_t GetChildCount() = 0;              // slot 54 (+0x1b0)
    virtual IChildWrapperB22b* GetChild(int32_t) = 0; // slot 55 (+0x1b8)
};

class CDropDownListB22b {
public:
    void* m_pVTable;                   // +0x00
    IChildContainerB22b* m_pContainer; // +0x08
    uint8_t m_Opaque10[0x3c];          // +0x10 // RULE-EXCEPTION: filler-member, opaque panel prefix
    bool m_bWrapNavigation;            // +0x4c
    uint8_t m_Opaque4D[0xcf];          // +0x4d // RULE-EXCEPTION: filler-member, opaque panel gap
    int32_t m_nSearchLimit;            // +0x11c

    bool IsChildVisible(int32_t nIndex) const {
        IChildWrapperB22b* pWrap = m_pContainer->GetChild(nIndex);
        SChildPanelNodeB22b* pNode = pWrap ? pWrap->GetInner() : nullptr;
        return pNode->m_pPanel->IsVisible();
    }

    // src: guess - finds next visible child with optional wraparound (client.dll:0xb18fd0)
    int32_t FindNextVisible(int32_t nStart) const;

    // src: guess - finds previous visible child with optional wraparound (client.dll:0xb19400)
    int32_t FindPrevVisible(int32_t nStart) const;
};
static_assert(offsetof(CDropDownListB22b, m_bWrapNavigation) == 0x4c, "m_bWrapNavigation");
static_assert(offsetof(CDropDownListB22b, m_nSearchLimit) == 0x11c, "m_nSearchLimit");

int32_t CDropDownListB22b::FindNextVisible(int32_t nStart) const {
    if (m_bWrapNavigation) {
        int32_t nIdx = (nStart + 1) % m_pContainer->GetChildCount();
        while (nIdx != nStart) {
            if (IsChildVisible(nIdx)) {
                break;
            }
            nIdx = (nIdx + 1) % m_pContainer->GetChildCount();
        }
        return (nIdx == nStart) ? -1 : nIdx;
    }
    int32_t nIdx = nStart + 1;
    while (nIdx < m_pContainer->GetChildCount() && !IsChildVisible(nIdx) && m_nSearchLimit <= 0) {
        ++nIdx;
    }
    return (nIdx >= m_pContainer->GetChildCount()) ? -1 : nIdx;
}

int32_t CDropDownListB22b::FindPrevVisible(int32_t nStart) const {
    if (m_bWrapNavigation) {
        int32_t nIdx = (nStart == 0) ? (m_pContainer->GetChildCount() - 1) : (nStart - 1);
        while (nIdx != nStart && !IsChildVisible(nIdx)) {
            nIdx = (nIdx == 0) ? (m_pContainer->GetChildCount() - 1) : (nIdx - 1);
        }
        return (nIdx == nStart) ? -1 : nIdx;
    }
    int32_t nIdx = nStart - 1;
    while (nIdx >= 0 && !IsChildVisible(nIdx) && m_nSearchLimit <= 0) {
        nIdx--;
    }
    return (nIdx < 0) ? -1 : nIdx;
}

// =============================================================================
// 3. CSS length/aspect-ratio size calculation (client.dll:0xb62780, 301 B, 4 twins)
// =============================================================================
class IScaledPanelB22b {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual void v61() = 0;
    virtual void v62() = 0;
    virtual void v63() = 0;
    virtual void v64() = 0;
    virtual void v65() = 0;
    virtual void v66() = 0;
    virtual void v67() = 0;
    virtual void v68() = 0;
    virtual void v69() = 0;
    virtual void v70() = 0;
    virtual void v71() = 0;
    virtual void v72() = 0;
    virtual void v73() = 0;
    virtual void v74() = 0;
    virtual void v75() = 0;
    virtual void v76() = 0;
    virtual void v77() = 0;
    virtual void v78() = 0;
    virtual void v79() = 0;
    virtual void v80() = 0;
    virtual void v81() = 0;
    virtual void v82() = 0;
    virtual void v83() = 0;
    virtual void v84() = 0;
    virtual void v85() = 0;
    virtual void v86() = 0;
    virtual void v87() = 0;
    virtual void v88() = 0;
    virtual void v89() = 0;
    virtual void v90() = 0;
    virtual void v91() = 0;
    virtual void v92() = 0;
    virtual void v93() = 0;
    virtual void v94() = 0;
    virtual void v95() = 0;
    virtual void v96() = 0;
    virtual void v97() = 0;
    virtual void v98() = 0;
    virtual void v99() = 0;
    virtual void v100() = 0;
    virtual void v101() = 0;
    virtual void v102() = 0;
    virtual void v103() = 0;
    virtual void v104() = 0;
    virtual void v105() = 0;
    virtual void v106() = 0;
    virtual void v107() = 0;
    virtual void v108() = 0;
    virtual float GetScaleX() = 0; // slot 109 (+0x368)
    virtual float GetScaleY() = 0; // slot 110 (+0x370)
};

class CUILengthBoxB22b {
public:
    void* m_pVTable;           // +0x00
    IScaledPanelB22b* m_pPanel;// +0x08
    uint8_t m_Opaque10[0x1c];  // +0x10 // RULE-EXCEPTION: filler-member, opaque box prefix
    float m_flWidth;           // +0x2c
    int32_t m_nWidthUnit;      // +0x30
    float m_flHeight;          // +0x34
    int32_t m_nHeightUnit;     // +0x38

    // src: guess - computes scaled width and height from CSS length units (client.dll:0xb62780)
    void ComputeSize(float flAvailW, float flAvailH, float* pOutW, float* pOutH) const;
};
static_assert(offsetof(CUILengthBoxB22b, m_flWidth) == 0x2c, "m_flWidth");
static_assert(offsetof(CUILengthBoxB22b, m_nHeightUnit) == 0x38, "m_nHeightUnit");

void CUILengthBoxB22b::ComputeSize(float flAvailW, float flAvailH, float* pOutW, float* pOutH) const {
    *pOutW = 0.0f;
    *pOutH = 0.0f;
    const int32_t nWUnit = m_nWidthUnit;
    if (nWUnit == 0) {
        return;
    }
    const int32_t nHUnit = m_nHeightUnit;
    if (nHUnit == 0) {
        return;
    }
    if (nWUnit == 6 || nHUnit == 5) {
        return;
    }
    if (nWUnit == 5 && nHUnit == 6) {
        return;
    }
    if (nWUnit == 3 || nWUnit == 4) {
        return;
    }
    if (nHUnit == 3 || nHUnit == 4) {
        return;
    }
    const float flScale = 0.01f;
    if (nWUnit == 5) {
        float flH = m_flHeight;
        if (nHUnit == 2) {
            flH = flH * flAvailH * flScale;
        }
        *pOutH = flH;
        *pOutW = flH * m_flWidth * flScale;
    } else if (nHUnit == 6) {
        float flW = m_flWidth;
        if (nWUnit == 2) {
            flW = flW * flAvailW * flScale;
        }
        *pOutW = flW;
        *pOutH = flW * m_flHeight * flScale;
    } else {
        float flW = m_flWidth;
        if (nWUnit == 2) {
            flW = flW * flAvailW * flScale;
        }
        *pOutW = flW;
        float flH = m_flHeight;
        if (m_nHeightUnit == 2) {
            flH = flH * flAvailH * flScale;
        }
        *pOutH = flH;
    }
    *pOutW *= m_pPanel->GetScaleX();
    *pOutH *= m_pPanel->GetScaleY();
}

// =============================================================================
// 4. panorama::CAnimatedImageStrip::Clone (client.dll:0xb07a50, 292 B, 3 twins)
// =============================================================================
namespace panorama {

class IImagePanelHostB22b {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual void v61() = 0;
    virtual void v62() = 0;
    virtual void v63() = 0;
    virtual void v64() = 0;
    virtual void v65() = 0;
    virtual void v66() = 0;
    virtual void v67() = 0;
    virtual void v68() = 0;
    virtual void v69() = 0;
    virtual void v70() = 0;
    virtual void v71() = 0;
    virtual void v72() = 0;
    virtual void v73() = 0;
    virtual void v74() = 0;
    virtual void v75() = 0;
    virtual void v76() = 0;
    virtual void v77() = 0;
    virtual void v78() = 0;
    virtual void v79() = 0;
    virtual void MarkDirty() = 0; // slot 80 (+0x280)
};

class IImageResourceB22b {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void AddRef() = 0;  // slot 10 (+0x50)
    virtual void Release() = 0; // slot 11 (+0x58)
};

struct SCopyableStrB22b {
    const char* m_pStr;
    void CopyFrom(const SCopyableStrB22b& other); // src: client.dll:0xbf6490
};

struct SImageVec4B22b {
    uint32_t x, y, z, w;
};

class CAnimatedImageStripBaseB22b {
public:
    void CopyBaseTo(CAnimatedImageStripBaseB22b* pDst) const; // src: client.dll:0xaf9f90
};

class CAnimatedImageStrip : public CAnimatedImageStripBaseB22b {
public:
    void* m_pVTable;               // +0x00
    IImagePanelHostB22b* m_pHost;  // +0x08
    uint8_t m_Opaque10[0x10];      // +0x10 // RULE-EXCEPTION: filler-member, opaque strip prefix
    int32_t m_nField20;            // +0x20
    int32_t m_nField24;            // +0x24
    int32_t m_nField28;            // +0x28
    uint8_t m_Opaque2C[0x14];      // +0x2c // RULE-EXCEPTION: filler-member, opaque strip gap
    SCopyableStrB22b m_Str40;      // +0x40
    int32_t m_nField48;            // +0x48
    int32_t m_nField4C;            // +0x4c
    int32_t m_nField50;            // +0x50
    int32_t m_nField54;            // +0x54
    int32_t m_nField58;            // +0x58
    SImageVec4B22b m_Vec5C;        // +0x5c
    SImageVec4B22b m_Vec6C;        // +0x6c
    SImageVec4B22b m_Vec7C;        // +0x7c
    uint8_t m_Byte8C;              // +0x8c
    uint8_t m_Opaque8D[0x03];      // +0x8d // RULE-EXCEPTION: filler-member, align padding
    bool m_bFlag90;                // +0x90
    uint8_t m_Opaque91[0x07];      // +0x91 // RULE-EXCEPTION: filler-member, align padding
    SCopyableStrB22b m_Str98;      // +0x98
    SCopyableStrB22b m_StrA0;      // +0xa0
    uint8_t m_ByteA8;              // +0xa8
    uint8_t m_OpaqueA9[0x1f];      // +0xa9 // RULE-EXCEPTION: filler-member, opaque strip gap
    IImageResourceB22b* m_pImage;  // +0xc8
    void* m_pFieldD0;              // +0xd0

    void SetImageResource(IImageResourceB22b* pImg) {
        m_pFieldD0 = nullptr;
        m_pHost->MarkDirty();
        if (m_pImage) {
            m_pImage->Release();
            m_pImage = nullptr;
        }
        if (pImg) {
            pImg->AddRef();
        }
        m_pImage = pImg;
        m_bFlag90 = false;
    }

    // src: RTTI - copies animated image strip state into destination (client.dll:0xb07a50)
    void CopyTo(CAnimatedImageStrip* pDst);
};
static_assert(offsetof(CAnimatedImageStrip, m_Str40) == 0x40, "m_Str40");
static_assert(offsetof(CAnimatedImageStrip, m_Vec5C) == 0x5c, "m_Vec5C");
static_assert(offsetof(CAnimatedImageStrip, m_bFlag90) == 0x90, "m_bFlag90");
static_assert(offsetof(CAnimatedImageStrip, m_ByteA8) == 0xa8, "m_ByteA8");
static_assert(offsetof(CAnimatedImageStrip, m_pImage) == 0xc8, "m_pImage");

void CAnimatedImageStrip::CopyTo(CAnimatedImageStrip* pDst) {
    CopyBaseTo(pDst);
    pDst->m_nField20 = m_nField20;
    pDst->m_nField24 = m_nField24;
    pDst->m_nField28 = m_nField28;
    pDst->m_ByteA8 = m_ByteA8;
    pDst->m_bFlag90 = m_bFlag90;
    pDst->SetImageResource(m_pImage);
    pDst->m_Str98.CopyFrom(m_Str98);
    pDst->m_StrA0.CopyFrom(m_StrA0);
    pDst->m_Str40.CopyFrom(m_Str40);
    pDst->m_nField48 = m_nField48;
    pDst->m_nField4C = m_nField4C;
    pDst->m_nField50 = m_nField50;
    pDst->m_nField54 = m_nField54;
    pDst->m_nField58 = m_nField58;
    pDst->m_Vec5C = m_Vec5C;
    pDst->m_Vec6C = m_Vec6C;
    pDst->m_Vec7C = m_Vec7C;
    pDst->m_Byte8C = m_Byte8C;
}

} // namespace panorama
