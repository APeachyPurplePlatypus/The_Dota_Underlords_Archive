// src: RTTI (.?AVCPanel2D@panorama@@ in client.dll);
//      imp:tier0.dll!V_stricmp_fast, imp:tier0.dll!CommandLine, imp:tier0.dll!Warning;
//      str "none", "stretch", "stretchx", "stretchy", "stretch-to-fit-preserve-aspect",
//          "stretch-to-fit-x-preserve-aspect", "stretch-to-fit-y-preserve-aspect",
//          "stretch-to-cover-preserve-aspect", "normal", "lowercase", "password", "email",
//          "numeric", "numericpassword", "url", "steamcode", "phonenumber",
//          "-find_unlocalized", "ProbablyUnlocalizedText",
//          "GetEyePosition() Can't get pstudiohdr ptr!\n";
//      verified against client.dll:0xb07650, 0xbb3db0, 0xb10b30, 0xaf0240.
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include.

#include "source2/panorama_ui_exact_p24.h"

namespace panorama {

struct CEnumNameEntry {
    uint32_t m_nValue;
    const char* m_pszName;
};

static const CEnumNameEntry s_ImageScalingTable[8] = {
    { 0, "none" },
    { 1, "stretch" },
    { 2, "stretchx" },
    { 3, "stretchy" },
    { 4, "stretch-to-fit-preserve-aspect" },
    { 5, "stretch-to-fit-x-preserve-aspect" },
    { 6, "stretch-to-fit-y-preserve-aspect" },
    { 7, "stretch-to-cover-preserve-aspect" },
};

// 1. ParseImageScalingEnum (client.dll:0xb07650, 108 B)
uint32_t ParseImageScalingEnum(const char* pszName) {
    for (uint32_t i = 0; i < 8; ++i) {
        if (V_stricmp_fast(s_ImageScalingTable[i].m_pszName, pszName) == 0) {
            return s_ImageScalingTable[i].m_nValue;
        }
    }
    return 0;
}

static const CEnumNameEntry s_TextEntryModeTable[9] = {
    { 0, "normal" },
    { 1, "lowercase" },
    { 2, "password" },
    { 3, "email" },
    { 4, "numeric" },
    { 5, "numericpassword" },
    { 6, "url" },
    { 7, "steamcode" },
    { 8, "phonenumber" },
};

// 2. ParseTextEntryModeEnum (client.dll:0xbb3db0, 108 B)
uint32_t ParseTextEntryModeEnum(const char* pszName) {
    for (uint32_t i = 0; i < 9; ++i) {
        if (V_stricmp_fast(s_TextEntryModeTable[i].m_pszName, pszName) == 0) {
            return s_TextEntryModeTable[i].m_nValue;
        }
    }
    return 0;
}

// 3. CPanel2DAttrOps::ClearProbablyUnlocalizedClass (client.dll:0xb10b30, 102 B)
void CPanel2DAttrOps::ClearProbablyUnlocalizedClass() {
    if (g_bCheckUnlocalizedInit) {
        g_bCheckUnlocalizedInit = false;
        if (CommandLine()->HasParm("-find_unlocalized")) {
            g_bCheckUnlocalizedActive = true;
            m_pPanel->RemoveClass("ProbablyUnlocalizedText");
            return;
        }
    }
    if (g_bCheckUnlocalizedActive) {
        m_pPanel->RemoveClass("ProbablyUnlocalizedText");
    }
}

} // namespace panorama

// 4. GetStudioModelEyePosition (client.dll:0xaf0240, 65 B)
void GetStudioModelEyePosition(const void* pStudioHdr, Vector* pOut) {
    if (!pStudioHdr) {
        Warning("GetEyePosition() Can't get pstudiohdr ptr!\n");
    } else {
        Vector tmp;
        Vector* pRes = QueryStudioEyePosInternal(pStudioHdr, &tmp);
        pOut->x = pRes->x;
        pOut->y = pRes->y;
        pOut->z = pRes->z;
    }
}
