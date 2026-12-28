// src: RTTI (.?AVCDebugStyleAnimation@panorama@@, .?AVCDebugStyleBlock@panorama@@),
//      str "InsertFrameRowButton" @ 0xcd8230, "DeleteFrameRowButton" @ 0xcd8260, "FrameRow" @ 0xcd81e8.
// panorama::CDebugStyleAnimation::OnActivated (client.dll:0xb95f70, 492 B, 3 chunks).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#include "source2/panorama/debug_style_block.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

namespace panorama {

class CDebugStyleAnimation : public CPanel2D {
public:
    CDebugStyleBlock* CreateFrameRow();                               // src: client.dll:0xb91e50
    bool OnActivated(const CPanelPtr<IUIPanel>& hPanel);              // src: client.dll:0xb95f70 guess: name

    StyleRuleLocation_t m_Location; // +0x20
    int32_t m_nAnimStateFlags;      // +0x28 guess: name (0x0 in CDebugStyleAnimation ctor)
    CPanel2D* m_pStyleLink;         // +0x30 str "StyleLink" (client.dll:0xb91600)
    CPanel2D* m_pAnimationName;     // +0x38 str "AnimationName" (client.dll:0xb91600)
    CPanel2D* m_pFrameSection;      // +0x40 str "FrameSection" (client.dll:0xb91600)
};
static_assert(offsetof(CDebugStyleAnimation, m_pFrameSection) == 0x40, "CDebugStyleAnimation::m_pFrameSection");

// client.dll:0xb95f70 (492 B, 3 chunks)
bool CDebugStyleAnimation::OnActivated(const CPanelPtr<IUIPanel>& hPanel) {
    IUIPanel* pTargetPanel = hPanel.Get();
    if (!pTargetPanel)
        return false;
    CPanel2D* pTarget = static_cast<CPanel2D*>(pTargetPanel->ClientPtr());
    if (!pTarget)
        return false;
    const char* pchID = pTarget->m_pPanel->GetID();
    if (V_stricmp_fast(pchID, "InsertFrameRowButton") == 0) {
        IUIPanel* pRowPanel = pTarget->m_pPanel->FindAncestor("FrameRow");
        CPanel2D* pRow = pRowPanel ? static_cast<CPanel2D*>(pRowPanel->ClientPtr()) : nullptr;
        CDebugStyleBlock* pNewBlock = CreateFrameRow();
        pNewBlock->CreatePropertyRow("", nullptr);
        IUIPanel* pNewRowPanel = pNewBlock->m_pPanel->FindAncestor("FrameRow");
        CPanel2D* pNewRow = pNewRowPanel ? static_cast<CPanel2D*>(pNewRowPanel->ClientPtr()) : nullptr;
        m_pFrameSection->MoveChildBefore(pNewRow, pRow);
        pNewBlock->m_pSelector->m_pPanel->SetFocus();
        return true;
    }
    if (V_stricmp_fast(pchID, "DeleteFrameRowButton") == 0) {
        IUIPanel* pRowPanel = pTarget->m_pPanel->FindAncestor("FrameRow");
        CPanel2D* pRow = pRowPanel ? static_cast<CPanel2D*>(pRowPanel->ClientPtr()) : nullptr;
        pRow->DeleteAsync(0.0f);
        return true;
    }
    return false;
}

} // namespace panorama
