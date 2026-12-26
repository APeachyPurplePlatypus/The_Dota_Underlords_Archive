#pragma once
// Standalone Source 2 Panorama CSS length-property interpolation declarations (Phase 18 Milestone 3).
// src: RTTI (.?AVCStylePropertyHeight@panorama@@, .?AVCStylePropertyWidth@panorama@@,
//            .?AVCStylePropertyMaxHeight@panorama@@, .?AVCStylePropertyMaxWidth@panorama@@ in client.dll);
//      verified against client.dll:0xb43ea0 (CStylePropertyHeight::Interpolate, 5ch, 380 B),
//      0xb43bd0 (CStylePropertyWidth::Interpolate, 5ch, 381 B),
//      0xb444a0 (CStylePropertyMaxHeight::Interpolate, 5ch, 380 B), and
//      0xb44320 (CStylePropertyMaxWidth::Interpolate, 5ch, 381 B).
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include /Iwork/include/source2`,
//                   0 `/d2`, 0 `/fp:fast`; reads panorama_style_border.h read-only; 0 opaque filler).

#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_style_border.h"

namespace panorama {

// src: client.dll:0xb43ea0/0xb43bd0 (IUIWindow layout screen dimensions at vtable slots 11/12 +0x58/+0x60)
class IUIStyleWindowSizeP18 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0;
    virtual uint32_t GetScreenWidth() = 0;  // slot 11 (+0x58)
    virtual uint32_t GetScreenHeight() = 0; // slot 12 (+0x60)
};

// src: client.dll:0xb43ea0/0xb43bd0 (CStyleSet layout scale & padding query at vtable slots 11 +0x58 & 91 +0x2d8)
class IUIStyleLayoutP18 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0;
    virtual void SetScale(const float* pScale) = 0; // slot 11 (+0x58)
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0;
    virtual void GetPadding(float flW, float flH, void* pContext,
                            float* pLeft, float* pTop, float* pRight, float* pBottom) = 0; // slot 91 (+0x2d8)
};

// src: client.dll:0xb43ea0/0xb43bd0 (IUIPanel layout queries used by CStyleProperty*::Interpolate)
class IUIPanelStyleContextP18 {
public:
    virtual void v000() = 0; virtual void v001() = 0; virtual void v002() = 0; virtual void v003() = 0;
    virtual void v004() = 0; virtual void v005() = 0; virtual void v006() = 0; virtual void v007() = 0;
    virtual void v008() = 0; virtual void v009() = 0; virtual void v010() = 0; virtual void v011() = 0;
    virtual void v012() = 0; virtual void v013() = 0; virtual void v014() = 0; virtual void v015() = 0;
    virtual void v016() = 0; virtual void v017() = 0; virtual void v018() = 0; virtual void v019() = 0;
    virtual void v020() = 0; virtual void v021() = 0; virtual void v022() = 0; virtual void v023() = 0;
    virtual void v024() = 0; virtual void v025() = 0; virtual void v026() = 0;
    virtual IUIPanelStyleContextP18* GetParent() = 0;  // slot 27 (+0xd8)
    virtual IUIStyleWindowSizeP18* GetUIWindow() = 0;  // slot 28 (+0xe0)
    virtual void v029() = 0; virtual void v030() = 0; virtual void v031() = 0; virtual void v032() = 0;
    virtual void v033() = 0; virtual void v034() = 0; virtual void v035() = 0; virtual void v036() = 0;
    virtual void v037() = 0; virtual void v038() = 0; virtual void v039() = 0; virtual void v040() = 0;
    virtual void v041() = 0; virtual void v042() = 0; virtual void v043() = 0; virtual void v044() = 0;
    virtual void v045() = 0; virtual void v046() = 0; virtual void v047() = 0; virtual void v048() = 0;
    virtual void v049() = 0; virtual void v050() = 0; virtual void v051() = 0; virtual void v052() = 0;
    virtual void v053() = 0; virtual void v054() = 0; virtual void v055() = 0; virtual void v056() = 0;
    virtual void v057() = 0; virtual void v058() = 0; virtual void v059() = 0; virtual void v060() = 0;
    virtual void v061() = 0; virtual void v062() = 0; virtual void v063() = 0; virtual void v064() = 0;
    virtual void v065() = 0; virtual void v066() = 0; virtual void v067() = 0;
    virtual IUIStyleLayoutP18* GetStyle() = 0;         // slot 68 (+0x220)
    virtual void v069() = 0; virtual void v070() = 0; virtual void v071() = 0; virtual void v072() = 0;
    virtual void v073() = 0; virtual void v074() = 0; virtual void v075() = 0; virtual void v076() = 0;
    virtual void v077() = 0; virtual void v078() = 0; virtual void v079() = 0; virtual void v080() = 0;
    virtual void v081() = 0; virtual void v082() = 0; virtual void v083() = 0; virtual void v084() = 0;
    virtual void v085() = 0; virtual void v086() = 0; virtual void v087() = 0; virtual void v088() = 0;
    virtual void v089() = 0; virtual void v090() = 0; virtual void v091() = 0; virtual void v092() = 0;
    virtual void v093() = 0; virtual void v094() = 0; virtual void v095() = 0; virtual void v096() = 0;
    virtual void v097() = 0; virtual void v098() = 0; virtual void v099() = 0; virtual void v100() = 0;
    virtual void v101() = 0;
    virtual float GetActualLayoutWidth() = 0;          // slot 102 (+0x330)
    virtual float GetActualLayoutHeight() = 0;         // slot 103 (+0x338)
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0;
    virtual float GetUIScale() = 0;                    // slot 111 (+0x378)
};

// src: RTTI (.?AVCStylePropertyHeight@panorama@@, client.dll:0xb43ea0, 5ch, 380 B)
class CStylePropertyHeight : public CStyleProperty {
public:
    CStylePropertyHeight() {}
    explicit CStylePropertyHeight(CStyleSymbol eSym) : CStyleProperty(eSym) {}

    CStyleLength m_Length; // +0x10

    void Interpolate(IUIPanelStyleContextP18* pPanel, const CStylePropertyHeight* pTarget, float flProgress);
};
static_assert(offsetof(CStylePropertyHeight, m_Length) == 0x10, "CStylePropertyHeight::m_Length");
static_assert(sizeof(CStylePropertyHeight) == 0x18, "CStylePropertyHeight size");

// src: RTTI (.?AVCStylePropertyWidth@panorama@@, client.dll:0xb43bd0, 5ch, 381 B)
class CStylePropertyWidth : public CStyleProperty {
public:
    CStylePropertyWidth() {}
    explicit CStylePropertyWidth(CStyleSymbol eSym) : CStyleProperty(eSym) {}

    CStyleLength m_Length; // +0x10

    void Interpolate(IUIPanelStyleContextP18* pPanel, const CStylePropertyWidth* pTarget, float flProgress);
};
static_assert(offsetof(CStylePropertyWidth, m_Length) == 0x10, "CStylePropertyWidth::m_Length");
static_assert(sizeof(CStylePropertyWidth) == 0x18, "CStylePropertyWidth size");

// src: RTTI (.?AVCStylePropertyMaxHeight@panorama@@, client.dll:0xb444a0, 5ch, 380 B)
class CStylePropertyMaxHeight : public CStyleProperty {
public:
    uint32_t m_nBoundMode; // +0x10
    CStyleLength m_Length; // +0x14

    void Interpolate(IUIPanelStyleContextP18* pPanel, const CStylePropertyMaxHeight* pTarget, float flProgress);
};
static_assert(offsetof(CStylePropertyMaxHeight, m_Length) == 0x14, "CStylePropertyMaxHeight::m_Length");
static_assert(sizeof(CStylePropertyMaxHeight) == 0x20, "CStylePropertyMaxHeight size");

// src: RTTI (.?AVCStylePropertyMaxWidth@panorama@@, client.dll:0xb44320, 5ch, 381 B)
class CStylePropertyMaxWidth : public CStyleProperty {
public:
    uint32_t m_nBoundMode; // +0x10
    CStyleLength m_Length; // +0x14

    void Interpolate(IUIPanelStyleContextP18* pPanel, const CStylePropertyMaxWidth* pTarget, float flProgress);
};
static_assert(offsetof(CStylePropertyMaxWidth, m_Length) == 0x14, "CStylePropertyMaxWidth::m_Length");
static_assert(sizeof(CStylePropertyMaxWidth) == 0x20, "CStylePropertyMaxWidth size");

} // namespace panorama
