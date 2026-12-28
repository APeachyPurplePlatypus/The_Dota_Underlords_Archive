// src: disasm server.dll:0x3b8aa0 / client.dll:0x277f40 (967 B); called from server.dll:0x3cc12d / client.dll:0x7e0625
//      passing (&fogParams + 8, &tod->m_DynamicKeys, &tod->m_DynamicValues).
// guess: function name (`FillFogFromTimeOfDay`) and helper callee name (`LinearRGBToColor`, server.dll:0xb8fb80 / client.dll:0xadff50).

#include "source2/client_fog_values.h"
#include "source2/color.h"
#include "source2/mathlib/vector.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/tier0/basetypes.h"
#include "source2/time_of_day_dynamic.h"

extern Vector vec3_origin; // src: server.dll:0x12557a0 / client.dll:0x111d0b0
Color LinearRGBToColor(const Vector& vLinear); // src: server.dll:0xb8fb80 / client.dll:0xadff50

// src: public Source SDK public/minmax.h 3-arg Max(val1, val2, val3) overload alongside tier0/basetypes.h Max(val1, val2)
template <class T>
inline T Max(T const& val1, T const& val2, T const& val3) {
    return (val1 > Max(val2, val3)) ? val1 : Max(val2, val3);
}

bool FillFogFromTimeOfDay(FogValues_t* pFog, const CTimeOfDayDynamicKeys& keys, const CTimeOfDayDynamicValues& values) {
    int nPrimaryIdx = keys.FindVector(CUtlStringToken(0x5fa91933u));
    Vector vPrimary = (nPrimaryIdx != -1) ? values.m_Vectors[nPrimaryIdx] : vec3_origin;

    int nSecondaryIdx = keys.FindVector(CUtlStringToken(0x0330c6e2u));
    Vector vSecondary = (nSecondaryIdx != -1) ? values.m_Vectors[nSecondaryIdx] : vPrimary;

    int nDirIdx = keys.FindVector(CUtlStringToken(0x1705237fu));
    Vector vDir = (nDirIdx != -1) ? values.m_Vectors[nDirIdx] : vec3_origin;

    int nStartIdx = keys.FindFloat(CUtlStringToken(0xc279c75cu));
    float flStart = (nStartIdx != -1) ? values.m_Floats[nStartIdx] : 0.0f;

    int nEndIdx = keys.FindFloat(CUtlStringToken(0x986d1061u));
    float flEnd = (nEndIdx != -1) ? values.m_Floats[nEndIdx] : 0.0f;

    int nMaxDensityIdx = keys.FindFloat(CUtlStringToken(0xa9b801dfu));
    float flMaxDensity = (nMaxDensityIdx != -1) ? values.m_Floats[nMaxDensityIdx] : 0.0f;

    int nExponentIdx = keys.FindFloat(CUtlStringToken(0xbdc036cdu));
    float flExponent = (nExponentIdx != -1) ? values.m_Floats[nExponentIdx] : 0.0f;

    float flScale = 0.001f;
    flScale = Max(flScale, Max(vPrimary.x, vPrimary.y, vPrimary.z));
    flScale = Max(flScale, Max(vSecondary.x, vSecondary.y, vSecondary.z));
    float flInvScale = 1.0f / flScale;

    pFog->blend = true;
    pFog->enable = (flMaxDensity > 0.0f);
    pFog->colorPrimary = static_cast<uint32_t>(LinearRGBToColor(vPrimary * flInvScale).GetRawColor());
    pFog->colorSecondary = static_cast<uint32_t>(LinearRGBToColor(vSecondary * flInvScale).GetRawColor());
    pFog->dirPrimary[0] = vDir.x;
    pFog->dirPrimary[1] = vDir.y;
    pFog->dirPrimary[2] = vDir.z;
    pFog->start = flStart;
    pFog->end = flEnd;
    pFog->maxdensity = flMaxDensity;
    pFog->exponent = flExponent;
    pFog->HDRColorScale = flScale;
    return true;
}
