// src: datadesc client.dll:0x002680 ("InputSetMessage" -> 0x082800); RTTI .?AVC_PointClientUIWorldTextPanel@@
// Reconstructed C_PointClientUIWorldTextPanel::InputSetMessage (client.dll:0x082800, 121 B).

#include "source2/client_point_world_text_panel.h"
#include "source2/variant.h"

extern char g_szInputVariantScratch[512]; // src: client.dll:0x1130a70

inline const char* InputValueText(const CVariant& value) {
    if (value.m_type == FIELD_CSTRING)
        return value.m_pszString;
    if (value.m_type == FIELD_STRING)
        return value.m_pszString ? value.m_pszString : "";
    value.ToString(g_szInputVariantScratch, sizeof(g_szInputVariantScratch));
    return g_szInputVariantScratch;
}

void C_PointClientUIWorldTextPanel_InputSetMessage(C_PointClientUIWorldTextPanel* pSelf, inputdata_t& inputdata) {
    pSelf->ApplyMessageText(InputValueText(inputdata.value));
    if (CPointOffScreenIndicatorUi* pIndicator = pSelf->m_pOffScreenIndicator) {
        pIndicator->m_bBeenEnabled = false;
        pIndicator->m_bHide = false;
    }
}
