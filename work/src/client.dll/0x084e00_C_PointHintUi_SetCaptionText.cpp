// src: schema C_PointHintUi::m_pszCaption, passed by client.dll:0x084dd0.
// src: guess - SetCaptionText decodes escapes for the localized "HintText" variable.
#include "source2/client_point_hint_ui.h"

void C_PointHintUi::SetCaptionText(const char* pszCaption)
{
    char text[512];
    char* out = text;
    for (unsigned i = 0; i < sizeof(text); ++i, ++out)
    {
        char ch = *pszCaption++;
        if (ch == '\\')
        {
            switch (*pszCaption)
            {
            case '\\': *out = '\\'; break;
            case 'n':  *out = '\n'; break;
            case 'r':  *out = '\r'; break;
            case 't':  *out = '\t'; break;
            default:   *out = *pszCaption; break;
            }
            ++pszCaption;
        }
        else
        {
            *out = ch;
        }
        if (!*out)
            break;
    }
    text[sizeof(text) - 1] = '\0';

    if (m_hPanel.Get())
        m_hPanel.Get()->SetDialogVariableLocString("HintText", text);
}
