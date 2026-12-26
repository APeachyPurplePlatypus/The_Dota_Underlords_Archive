#pragma once
// src: RTTI (.?AVCPanel2D@panorama@@ in client.dll);
//      imp:tier0.dll!V_stricmp_fast, imp:tier0.dll!CommandLine, imp:tier0.dll!Warning;
//      str "none", "stretch", "stretchx", "stretchy", "stretch-to-fit-preserve-aspect",
//          "stretch-to-fit-x-preserve-aspect", "stretch-to-fit-y-preserve-aspect",
//          "stretch-to-cover-preserve-aspect", "normal", "lowercase", "password", "email",
//          "numeric", "numericpassword", "url", "steamcode", "phonenumber",
//          "-find_unlocalized", "ProbablyUnlocalizedText",
//          "GetEyePosition() Can't get pstudiohdr ptr!\n";
//      verified against client.dll:0xb07650, 0xbb3db0, 0xb10b30, 0xaf0240.
// Standalone Source 2 client Panorama/UI header
// (reads frozen panorama_panel2d.h, tier0_commandline.h, mathlib_types.h 100% read-only;
//  zero frozen-header edits, zero pad virtuals, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/tier0_commandline.h"
#include "source2/mathlib_types.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
__declspec(dllimport) void Warning(const char* pMsg, ...);                // src: imp:tier0.dll!Warning
}

namespace panorama {

uint32_t ParseImageScalingEnum(const char* pszName);  // 0xb07650 (108 B)
uint32_t ParseTextEntryModeEnum(const char* pszName); // 0xbb3db0 (108 B)

extern bool g_bCheckUnlocalizedInit;   // src: client.dll:0x104ba96
extern bool g_bCheckUnlocalizedActive; // src: client.dll:0x11219d2

class CPanel2DAttrOps : public CPanel2D {
public:
    void ClearProbablyUnlocalizedClass(); // 0xb10b30 (102 B)
};
static_assert(sizeof(CPanel2DAttrOps) == sizeof(CPanel2D), "CPanel2DAttrOps size");

} // namespace panorama

extern Vector* QueryStudioEyePosInternal(const void* pStudioHdr, Vector* pOut); // src: client.dll:0xaef200
void GetStudioModelEyePosition(const void* pStudioHdr, Vector* pOut);           // 0xaf0240 (65 B)
