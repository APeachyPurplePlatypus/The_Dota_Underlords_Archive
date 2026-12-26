// src: RTTI (.?AVCTextEntry@panorama@@, vtable client.dll:0xcd19a0 slot 69); str "multiline", "textmode"
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_panel2d.h"
#include "../../include/source2/panorama/debug_property_output.h"

namespace panorama {

// guess: name. Name of an input mode (table client.dll:0xcdc610, nine entries, otherwise "Unknown").
const char* TextInputModeName(int32_t eInputMode); // src: client.dll:0xbb3e70

// client.dll:0xb69e40
void CTextEntry::GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) {
    CPanel2D::GetDebugPropertyInfo(pvecProperties);
    pvecProperties->AddToTail(new DebugPropertyOutput_t("multiline", m_bMultiline ? "true" : "false"));
    pvecProperties->AddToTail(new DebugPropertyOutput_t("textmode", TextInputModeName(m_eInputMode)));
}

} // namespace panorama
