// src: RTTI .?AVCStylePropertyScale2DCentered@panorama@@ (vtable client.dll:0xcc9768) and
//      .?AVCStylePropertyRotate2DCentered@panorama@@ (vtable client.dll:0xcc99f8), slot 6 of both: comma separated numbers.
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_style_border.h"
#include "source2/panorama_style_p16.h"
#include "source2/panorama_style_props_p19.h"
#include "source2/tier1/utlvector.h"

namespace panorama {

bool BParseStyleFloat(float* pflValue, const char* pchText, const char** ppchEnd);    // src: client.dll:0xb3a290
bool BParseAngleDegrees(float* pflDegrees, const char* pchText, const char** ppchEnd); // src: client.dll:0xb33a10
bool BSkipStyleComma(const char* pchText, const char** ppchEnd);                       // src: client.dll:0xb3c810

class CStylePropertyScale2DCenteredParse : public CStylePropertyScale2DCentered {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pchValue); // slot 6: client.dll:0xb48330 (466 B)
};

class CStylePropertyRotate2DCenteredParse : public CStylePropertyRotate2DCentered {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pchValue); // slot 6: client.dll:0xb487e0 (419 B)
};

typedef bool (*StyleFloatParser_t)(float* pflValue, const char* pchText, const char** ppchEnd);

// guess: name; the form of BParseLengthList (client.dll:0xb14380) for numbers, inline in both parsers
static bool BParseFloatList(CUtlVector<float>* pvecValues, StyleFloatParser_t pfnParse, const char* pchText) {
    while (*pchText) {
        float flValue;
        if (!pfnParse(&flValue, pchText, &pchText))
            return false;
        pvecValues->AddToTail(flValue);
        if (!BSkipStyleComma(pchText, &pchText)) {
            pchText = SkipStyleWhitespace(pchText);
            if (*pchText)
                return false;
        }
    }
    return true;
}

// "<scale>" for both axes, or "<x>, <y>"
bool CStylePropertyScale2DCenteredParse::BParseProperty(const CStyleSymbol& sym, const char* pchValue) {
    CUtlVector<float> vecValues;
    if (!BParseFloatList(&vecValues, &BParseStyleFloat, pchValue))
        return false;
    if (vecValues.Count() < 1 || vecValues.Count() > 2)
        return false;
    if (vecValues.Count() == 2) {
        m_flScaleX = vecValues[0];
        m_flScaleY = vecValues[1];
    } else if (vecValues.Count() == 1) {
        m_flScaleX = m_flScaleY = vecValues[0];
    }
    return true;
}

bool CStylePropertyRotate2DCenteredParse::BParseProperty(const CStyleSymbol& sym, const char* pchValue) {
    CUtlVector<float> vecValues;
    if (!BParseFloatList(&vecValues, &BParseAngleDegrees, pchValue))
        return false;
    if (vecValues.Count() < 1 || vecValues.Count() > 1)
        return false;
    m_flValue = vecValues[0];
    return true;
}

} // namespace panorama
