// src: RTTI .?AVCStylePropertyHueShift@panorama@@ (client.dll); degree value parsed by client.dll:0xb33a10, scaled by 1/360
// Style property parse method; compiled with --toolset 14.29.30037 --profile valve -- /fp:fast /I work/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_style_p16.h"
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_props_p19.h"

namespace panorama {

extern bool FUN_b33a10(float* pOut, const char* pszText, const char** ppEnd); // src: client.dll:0xb33a10

class CStylePropertyHueShiftOps : public CStylePropertyHueShift {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb489a0 (77 B)
};

bool CStylePropertyHueShiftOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    float flDegrees = 0.0f;
    if (!FUN_b33a10(&flDegrees, pszValue, &pszValue)) {
        return false;
    }
    m_flValue = flDegrees * (1.0f / 360.0f);
    return true;
}

} // namespace panorama
