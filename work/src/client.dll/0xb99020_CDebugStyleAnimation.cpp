#include "source2/panorama_styles_events_p25.h"
#include "source2/panorama_panel2d.h"
#include "source2/panorama/debug_style_animation.h"
#include "source2/panorama/debug_style_block.h"
#include "source2/panorama/iuilayoutmanager.h"
#include "source2/tier1/fmtstr.h"

namespace panorama {

// src: guess - the DebugStyleAnimation handler at client.dll:0xb967b0 commits the edited @keyframes rule.
void RefreshDebugBlockB(void* panel) {
    auto* animation = static_cast<CDebugStyleAnimation*>(panel);
    if (animation->m_symAnimationFile.m_nId == CDebugStyleAnimation::kInvalidFile)
        return;

    CFmtStrN<8192> rule;
    auto* name = static_cast<CTextEntry*>(animation->m_pAnimationName);
    rule.AppendFormat("@keyframes '%s'\r\n{\r\n", name->GetText());
    for (int i = 0; i < animation->m_pFrameSection->GetChildCount(); ++i) {
        if (i > 0)
            rule.AppendFormat("\t\r\n");

        CPanel2D* frame = animation->m_pFrameSection->GetChild(i);
        auto* block = static_cast<CDebugStyleBlock*>(ToPanel2D(frame->m_pPanel->FindChild("FrameStyleBlock")));
        if (block->m_vecErrorRows.m_nSize > 0)
            return;

        block->WriteStyleText(&rule);
        rule.AppendFormat("\r\n");
    }
    rule.AppendFormat("}");

    UIEngine()->UILayoutManager()->SaveLayoutFile(
        StyleRuleKind::Keyframes, animation->m_symAnimationFile, animation->m_nAnimationLine, rule.Get());
}

} // namespace panorama
