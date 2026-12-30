// src: RTTI .?AVCLabel@panorama@@ (vtable client.dll:0xcc0520 slot 76); overrides CPanel2D::InitClonedPanel (0xaf9f90).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuilocalization.h"

namespace panorama {

void CopyStringList(const CUtlVector<CUtlString>* pFrom, CUtlVector<CUtlString>*& pTo); // src: client.dll:0xb0a5f0

LabelColor_t g_DefaultTextRangeColor(127, 127, 127, 0); // src: client.dll:0x104ba70

// client.dll:0xb0ca00
void CLabel::InitClonedPanel(CPanel2D* pOther) {
    CPanel2D::InitClonedPanel(pOther);
    CLabel* pClone = static_cast<CLabel*>(pOther);

    pClone->m_bTextChanged = true;
    pClone->m_bUnk70 = true;
    pClone->m_nMaxTextLength = m_nMaxTextLength;
    pClone->m_eTextLimitMode = m_eTextLimitMode;
    pClone->m_eTextType = m_eTextType;

    pClone->m_vecRanges.EnsureCapacity(m_vecRanges.Count());
    for (int i = 0; i < m_vecRanges.Count(); ++i) {
        int nIdx = pClone->m_vecRanges.AddToTail();
        pClone->m_vecRanges[nIdx] = m_vecRanges[i];
    }

    CopyStringList(m_pvecLinkEvents, pClone->m_pvecLinkEvents);
    CopyStringList(m_pvecMouseOverEvents, pClone->m_pvecMouseOverEvents);
    CopyStringList(m_pvecMouseOutEvents, pClone->m_pvecMouseOutEvents);
    CopyStringList(m_pvecContextMenuEvents, pClone->m_pvecContextMenuEvents);

    m_pHoverRange = nullptr;
    m_pMouseDownRange = nullptr;

    if (m_Text.m_pBuffer) {
        ILabelTextBuffer* pBuf =
            UIEngine()->UILocalize()->CloneString(pClone->UIPanel(), m_Text.m_pBuffer, m_eTextType == 2, true);
        pClone->m_Text.SetShared(pBuf);
    } else {
        pClone->m_Text.Clear();
    }
}

} // namespace panorama
