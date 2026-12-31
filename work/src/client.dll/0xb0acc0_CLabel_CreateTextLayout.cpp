#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/iuitextlayout.h"
#include "source2/panorama_style_props_p19.h"

namespace panorama {

extern uint8_t g_SymForegroundColor; // src: client.dll:0x11221a8
bool BParseVerticalAlign(uint8_t* align, const char* value, const char** end); // src: client.dll:0xb3c190

// src: guess - client.dll:0xb0acc0 builds the label layout and applies markup ranges.
IUITextLayout* CLabel::CreateTextLayout(float width, float height, bool useDesiredSize, const char* text, float fontSizeOverride) {
    constexpr uint8_t overflowEllipsis = 1;
    constexpr uint8_t defaultVerticalAlign = 0;
    constexpr uint8_t unset = 0xff;
    constexpr uint8_t noDecoration = 0;
    constexpr uint8_t underline = 1;
    constexpr uint8_t lineThrough = 2;
    constexpr uint32_t white = 0xffffffff;

    const char* font = nullptr;
    float size;
    EFontStyle style;
    EFontWeight weight;
    EFontStretch stretch;
    m_pPanel->AccessIUIStyle()->GetFont(&font, &size, &style, &weight, &stretch);

    bool wrap;
    uint8_t overflow;
    m_pPanel->AccessIUIStyle()->GetTextWrap(&wrap);
    m_pPanel->AccessIUIStyle()->GetTextOverflow(&overflow);
    const bool ellipsis = overflow == overflowEllipsis;

    ETextAlign align;
    int letterSpacing;
    float lineHeight;
    m_pPanel->AccessIUIStyle()->GetTextAlign(&align);
    m_pPanel->AccessIUIStyle()->GetLetterSpacing(&letterSpacing);
    m_pPanel->AccessIUIStyle()->GetLineHeight(&lineHeight);

    if (fontSizeOverride > 0)
        size = fontSizeOverride;
    if (!text)
        text = m_Text.m_pBuffer ? m_Text->GetText() : "";

    IUITextLayout* layout = UIEngine()->CreateTextLayout(text, font, size, lineHeight, weight, style, stretch,
                                                        align, wrap, ellipsis, letterSpacing, width, height);
    if (layout) {
        for (int i = 0; i < m_vecRanges.Count(); ++i) {
            const LabelTextRange_t& range = m_vecRanges[i];
            if (!range.m_pStyle)
                continue;

            const char* rangeFont = nullptr;
            float rangeSize;
            EFontStyle rangeStyle;
            EFontWeight rangeWeight;
            EFontStretch rangeStretch;
            range.m_pStyle->GetFontOverrides(&rangeFont, &rangeSize, &rangeStyle, &rangeWeight, &rangeStretch);

            uint8_t decoration = unset;
            if (range.m_pStyle->HasProperty(g_SymTextDecoration))
                range.m_pStyle->GetTextDecoration(&decoration);
            uint8_t decorationStyle = unset;
            if (range.m_pStyle->HasProperty(g_SymTextDecorationStyle))
                range.m_pStyle->GetTextDecorationStyle(&decorationStyle);
            CStyleSymbol foreground;
            foreground.m_nId = g_SymForegroundColor;
            const bool hasColor = range.m_pStyle->HasProperty(foreground);

            if (rangeFont)
                layout->SetFontFamily(range.m_nStart, range.m_nEnd, rangeFont);
            if (rangeSize != k_flStylePropertyUnset)
                layout->SetFontSize(range.m_nStart, range.m_nEnd, rangeSize);
            if (rangeStyle != unset)
                layout->SetFontStyle(range.m_nStart, range.m_nEnd, rangeStyle);
            if (rangeWeight != unset)
                layout->SetFontWeight(range.m_nStart, range.m_nEnd, rangeWeight);
            if (rangeStretch != unset)
                layout->SetFontStretch(range.m_nStart, range.m_nEnd, rangeStretch);

            if (decoration == noDecoration) {
                layout->SetUnderline(range.m_nStart, range.m_nEnd, false);
                layout->SetStrikethrough(range.m_nStart, range.m_nEnd, false);
            } else if (decoration == underline) {
                layout->SetUnderline(range.m_nStart, range.m_nEnd, true);
            } else if (decoration == lineThrough) {
                layout->SetStrikethrough(range.m_nStart, range.m_nEnd, true);
            }
            if (hasColor)
                layout->SetColor(range.m_nStart, range.m_nEnd, white);
            if (decorationStyle)
                layout->SetDecorationStyle(range.m_nStart, range.m_nEnd, decorationStyle);

            if (range.m_strInlinePanelID.IsEmpty())
                continue;
            IUIPanel* child = m_pPanel->FindChild(range.m_strInlinePanelID.Get());
            CPanel2D* panel = child ? static_cast<CPanel2D*>(child->ClientPtr()) : nullptr;
            if (!panel)
                continue;

            const float panelWidth = useDesiredSize ? panel->m_pPanel->GetDesiredLayoutWidth() : panel->m_pPanel->GetActualLayoutWidth();
            const float panelHeight = useDesiredSize ? panel->m_pPanel->GetDesiredLayoutHeight() : panel->m_pPanel->GetActualLayoutHeight();

            float left, top, right, bottom;
            panel->m_pPanel->AccessIUIStyle()->GetComputedMargin(width, height, &left, &top, &right, &bottom);

            uint8_t verticalAlign = defaultVerticalAlign;
            static CPanoramaSymbol verticalAlignAttribute("vertical-align");
            const char* value = panel->m_pPanel->GetAttribute(verticalAlignAttribute, "");
            if (value && *value)
                BParseVerticalAlign(&verticalAlign, value, &value);

            layout->SetInlinePanelSize(range.m_nStart, panelWidth + left + right, panelHeight + top + bottom, verticalAlign);
        }
    }
    return layout;
}

} // namespace panorama
