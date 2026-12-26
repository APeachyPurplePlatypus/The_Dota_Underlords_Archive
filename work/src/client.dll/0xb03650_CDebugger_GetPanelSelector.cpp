// src: str "%s", "#%s", ".%s"; callers client.dll:0xb8c923, 0xb8cb05, 0xb93cd8 pass a buffer of 1024 or 256 characters.
//      Writes the selector text of a panel ("Type#id.class:hover") for the panel debugger. guess: function name.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debugger.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) int _V_strncpy(char* pDest, const char* pSrc, int nMaxLen); // src: imp:tier0.dll!_V_strncpy

namespace panorama {

const uint32_t k_unInspectFlag = 0x20; // guess: name; the debugger does not show its own ":inspect" mark

void AppendPseudoClassFlags(CFmtStr1024* pOut, uint32_t unFlags); // src: client.dll:0xb4ea50 appends ":<flag name>" per flag. guess: name

// client.dll:0xb03650. Returns whether the text did not fit.
bool GetPanelSelector(char* pchOut, uint32_t nOutSize, IUIPanel* pPanel) {
    CFmtStr1024 strSelector("%s", pPanel->ClientPtr()->GetPanelType().String());
    if (pPanel->GetID()[0])
        strSelector.AppendFormat("#%s", pPanel->GetID());
    // The public SDK FOR_EACH_VEC evaluates the vector expression twice per round (IsUtlVector and Count).
    for (int i = 0; pPanel->GetClasses(), i < pPanel->GetClasses().Count(); ++i)
        strSelector.AppendFormat(".%s", pPanel->GetClasses()[i].String());
    AppendPseudoClassFlags(&strSelector, pPanel->GetStyleFlags() & ~k_unInspectFlag);
    _V_strncpy(pchOut, strSelector.Get(), nOutSize);
    return nOutSize < static_cast<uint32_t>(strSelector.Length() + 1);
}

} // namespace panorama
