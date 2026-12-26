// src: str ":%s", "Unknown"; table client.dll:0xccc730 of { flag, name } pairs ("hover", "focus", "active",
//      "disabled", "enabled", "inspect", "selected", "descendantfocus", "parentdisabled", "layoutloading",
//      "layoutfailed", "activationdisabled", "hscroll", "vscroll") (client.dll:0xb4ea50)
// guess: appends ":<pseudo-class>" for each set bit of a panel's pseudo-class flags (name unknown; the panel
// selector text builder client.dll:0xb03650 calls it after "#%s" and ".%s"). The name lookup inlines.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /fp:fast (panorama area).
#include "include/w162_fmtstr.h"

namespace panorama {

struct PseudoClassName_t { // guess: names; 16-byte entries
    uint32_t m_unFlag;      // +0x00
    const char* m_pszName;  // +0x08
};
extern const PseudoClassName_t g_PseudoClassNames[15]; // src: client.dll:0xccc730

inline const char* PseudoClassToString(uint32_t unFlag) { // guess: name
    for (uint32_t i = 0; i < 15; ++i) {
        if (g_PseudoClassNames[i].m_unFlag == unFlag)
            return g_PseudoClassNames[i].m_pszName;
    }
    return "Unknown";
}

void FUN_00b4ea50(CFmtStr1024* pOut, uint32_t unFlags) {
    for (int i = 0; i < 32; ++i) {
        uint32_t unFlag = 1u << i;
        if (unFlags & unFlag)
            pOut->AppendFormat(":%s", PseudoClassToString(unFlag));
    }
}

} // namespace panorama
