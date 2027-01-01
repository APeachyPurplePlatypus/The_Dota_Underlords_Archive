// src: guess - CLabel resolves its inline markup against the panel's layout file.
#include "source2/mathlib/vector.h"
#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuilayoutmanager.h"
#include "source2/panorama/iuipanelstyle.h"

namespace panorama {

// src: guess - the layout file supplies opaque cascade entries copied by client.dll:0xb0d010.
struct CascadeStyleFileInfo_t {
    const void* m_pFile;
    const void* m_pRule;
    uint64_t m_nPriority;
};
static_assert(sizeof(CascadeStyleFileInfo_t) == 24, "Cascade style entry stride");

// src: guess - client.dll:0xb4dd40 initializes a selector without classes or a parent.
struct StyleSelector_t {
    StyleSelector_t();

    CPanoramaSymbol m_type;
    uint32_t m_state;
    const CPanoramaSymbol* m_pClasses;
    int m_nClasses;
    const char* m_pchID;
    bool m_bInline;
    IUIPanel* m_pParent;
};
static_assert(sizeof(StyleSelector_t) == 48, "Inline selector size");

// src: str - panel registrations at client.dll:0x064ce0 and 0x065710..0x065890.
extern CPanoramaSymbol g_symPanel;
extern CPanoramaSymbol g_symAnchor;
extern CPanoramaSymbol g_symBold;
extern CPanoramaSymbol g_symItalic;
extern CPanoramaSymbol g_symEmphasis;
extern CPanoramaSymbol g_symHeading1;
extern CPanoramaSymbol g_symHeading2;
extern CPanoramaSymbol g_symPre;

enum LabelMarkup {
    Anchor = 1,
    Bold = 2,
    Italic = 4,
    Emphasis = 8,
    Heading1 = 0x40,
    Heading2 = 0x80,
    Preformatted = 0x200,
};

void CLabel::OnRangeStyleChanged() {
    IUILayoutManager* manager = UIEngine()->UILayoutManager();
    CPanoramaSymbol path = m_pPanel->GetLayoutFile();
    IUILayoutFile* layout = manager->GetLayoutFile(path);
    if (!layout)
        return;

    CUtlVector<CascadeStyleFileInfo_t> styles;
    for (int i = 0; i < m_vecRanges.Count(); ++i) {
        LabelTextRange_t& range = m_vecRanges[i];
        if (!range.m_pStyle)
            range.m_pStyle = UIEngine()->AllocPanelStyle(nullptr);

        Vector scale = m_pPanel->GetActualUIScale();
        Vector oldScale = range.m_pStyle->GetUIScale();
        if (scale != oldScale) {
            range.m_pStyle->SetUIScale(scale);
            range.m_pStyle->Rescale(oldScale, scale, oldScale, scale);
        }

        styles.RemoveAll();
        auto appendMatches = [&, layout](CPanoramaSymbol tag, uint32_t state) {
            StyleSelector_t selector;
            selector.m_type = tag;
            selector.m_pParent = UIPanel();
            selector.m_bInline = true;
            selector.m_state = state;
            if (range.m_vecClasses.Count()) {
                selector.m_pClasses = range.m_vecClasses.Base();
                selector.m_nClasses = range.m_vecClasses.Count();
            }

            CUtlVector<CascadeStyleFileInfo_t> matches;
            layout->BuildMatchingStyleList(&matches, selector, false);
            styles.AddMultipleToTail(matches.Count(), matches.Base());
        };

        if (range.m_vecClasses.Count())
            appendMatches(g_symPanel, range.m_unFlags);
        if (range.m_unMarkup & Anchor)
            appendMatches(g_symAnchor, range.m_unFlags);
        if (range.m_unMarkup & Bold)
            appendMatches(g_symBold, range.m_unFlags);
        if (range.m_unMarkup & Italic)
            appendMatches(g_symItalic, range.m_unFlags);
        if (range.m_unMarkup & Emphasis)
            appendMatches(g_symEmphasis, range.m_unFlags);
        if (range.m_unMarkup & Heading1)
            appendMatches(g_symHeading1, range.m_unFlags);
        if (range.m_unMarkup & Heading2)
            appendMatches(g_symHeading2, range.m_unFlags);
        if (range.m_unMarkup & Preformatted)
            appendMatches(g_symPre, range.m_unFlags);

        if (range.m_ColorHover != g_DefaultTextRangeColor) {
            LabelColor_t color;
            if (!range.m_pStyle->GetColor(&color) || color != range.m_ColorHover)
                range.m_pStyle->SetColor(range.m_ColorHover);
        }

        enum : uint8_t { RepaintAll = 0, RepaintComposition = 1 };
        uint8_t repaint;
        bool layoutChanged = false;
        if (layout->ApplyStyles(range.m_pStyle, styles, &repaint, &layoutChanged)) {
            if (repaint == RepaintAll)
                SetRepaint(RepaintAll);
            else if (repaint == RepaintComposition)
                SetRepaint(RepaintComposition);
        }
    }
}

} // namespace panorama
