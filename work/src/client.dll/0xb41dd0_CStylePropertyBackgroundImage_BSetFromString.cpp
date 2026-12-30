// src: RTTI (.?AVCStylePropertyBackgroundImage@panorama@@, .?AVCStyleProperty@panorama@@ in client.dll)
//      str "none" @ 0xd1bf00, "auto" @ 0xcc36bc, "cover" @ 0xccdaf8;
//      imp: tier0.dll!V_stricmp_fast, tier0.dll!_V_strnicmp_fast, tier0.dll!g_pMemAlloc.
// panorama::CStylePropertyBackgroundImage::BSetFromString (client.dll:0xb41dd0, 2252 B, slot 6).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <float.h>

#include "source2/panorama_style_bgimage.h"
#include "source2/panorama_style_opacitymask.h"
#include "source2/tier1/utlmemory_external.h"

extern "C" {
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: tier0.dll!_V_strnicmp_fast
}

namespace panorama {

bool CStylePropertyBackgroundImage::BSetFromString(CStyleSymbol symParsedName, const char* pchString) {
    if (symParsedName == g_SymBackgroundImage) {
        int i = 0;
        pchString = SkipStyleWhitespace(pchString);
        while (*pchString) {
            if (V_stricmp_fast("none", pchString) == 0) {
                if (m_vecLayers.Count() < i + 1) {
                    AddLayer();
                }
                CBackgroundImageLayer* pLayer = m_vecLayers[i];
                pLayer->m_nLoadState = 1;
                pLayer->m_strUrl.Purge();
                pchString += 4;
            } else {
                CStyleImageString strUrl;
                if (!BParseStyleImageUrl(&strUrl, pchString, &pchString)) {
                    return false;
                }
                const char* pchUrl = strUrl.m_pString;
                if (!pchUrl) {
                    return false;
                }
                if (m_vecLayers.Count() < i + 1) {
                    AddLayer();
                }
                CBackgroundImageLayer* pLayer = m_vecLayers[i];
                pLayer->m_nLoadState = 2;
                pLayer->m_strUrl.Set(pchUrl);
            }
            BSkipStyleComma(pchString, &pchString);
            pchString = SkipStyleWhitespace(pchString);
            ++i;
        }
        for (; i < m_vecLayers.Count(); ++i) {
            CBackgroundImageLayer* pLayer = m_vecLayers[i];
            pLayer->m_nLoadState = 0;
            pLayer->m_strUrl.Purge();
        }
    } else if (symParsedName == g_SymBackgroundPosition) {
        const char* pchCur = pchString;
        CUtlVector<CBackgroundImagePosition> vecPositions;
        while (*pchCur) {
            CBackgroundImagePosition pos;
            if (!pos.BParse(pchCur, &pchCur)) {
                return false;
            }
            UtlVectorAddToTail(vecPositions, pos);
            if (!BSkipStyleComma(pchCur, &pchCur)) {
                pchCur = SkipStyleWhitespace(pchCur);
                if (*pchCur != '\0') {
                    return false;
                }
            }
        }
        if (vecPositions.Count() == 0) {
            return false;
        }
        for (int i = 0; i < vecPositions.Count(); ++i) {
            if (m_vecLayers.Count() < i + 1) {
                AddLayer();
            }
            m_vecLayers[i]->m_Position = vecPositions[i];
        }
        CBackgroundImagePosition defaultPos;
        for (int i = vecPositions.Count(); i < m_vecLayers.Count(); ++i) {
            m_vecLayers[i]->m_Position = defaultPos;
        }
    } else if (symParsedName == g_SymBackgroundSize) {
        char szAuto[] = "auto";
        char szContain[] = "contain";
        char szCover[] = "cover";
        int i = 0;
        pchString = SkipStyleWhitespace(pchString);
        while (*pchString) {
            CStyleLength width(FLT_MIN, 0);
            uint8_t eSizeMode = 0;
            if (_V_strnicmp_fast(pchString, szAuto, sizeof(szAuto) - 1) == 0) {
                pchString += sizeof(szAuto) - 1;
                width.m_flValue = FLT_MAX;
                width.m_eUnits = 1;
            } else if (_V_strnicmp_fast(pchString, szContain, sizeof(szContain) - 1) == 0) {
                pchString += sizeof(szContain) - 1;
                eSizeMode = 1;
            } else if (_V_strnicmp_fast(pchString, szCover, sizeof(szCover) - 1) == 0) {
                pchString += sizeof(szCover) - 1;
                eSizeMode = 2;
            } else if (!CStyleLength::BParseLength(&width, pchString, &pchString, 1.0f)) {
                return false;
            }

            pchString = SkipStyleWhitespace(pchString);
            if (*pchString == '\0' || *pchString == ',') {
                int nLayer = i++;
                if (eSizeMode != 0) {
                    if (m_vecLayers.Count() < i) {
                        AddLayer();
                    }
                    CBackgroundImageLayer* pLayer = m_vecLayers[nLayer];
                    pLayer->m_bSizeCoverOrContain = eSizeMode;
                    pLayer->m_Width.m_flValue = FLT_MAX;
                    pLayer->m_Width.m_eUnits = 1;
                    pLayer->m_Height.m_flValue = FLT_MAX;
                    pLayer->m_Height.m_eUnits = 1;
                } else {
                    if (m_vecLayers.Count() < i) {
                        AddLayer();
                    }
                    CBackgroundImageLayer* pLayer = m_vecLayers[nLayer];
                    pLayer->m_Width = width;
                    pLayer->m_Height = width;
                    pLayer->m_bSizeCoverOrContain = 0;
                }
            } else {
                if (eSizeMode != 0) {
                    return false;
                }
                CStyleLength height(FLT_MIN, 0);
                if (_V_strnicmp_fast(pchString, szAuto, sizeof(szAuto) - 1) == 0) {
                    pchString += sizeof(szAuto) - 1;
                    height.m_flValue = FLT_MAX;
                    height.m_eUnits = 1;
                } else if (!CStyleLength::BParseLength(&height, pchString, &pchString, 1.0f)) {
                    return false;
                }
                int nLayer = i++;
                if (m_vecLayers.Count() < i) {
                    AddLayer();
                }
                CBackgroundImageLayer* pLayer = m_vecLayers[nLayer];
                pLayer->m_Width = width;
                pLayer->m_Height = height;
                pLayer->m_bSizeCoverOrContain = 0;
            }

            BSkipStyleComma(pchString, &pchString);
            pchString = SkipStyleWhitespace(pchString);
        }
        CStyleLength unsetLen(FLT_MIN, 0);
        for (; i < m_vecLayers.Count(); ++i) {
            CBackgroundImageLayer* pLayer = m_vecLayers[i];
            pLayer->m_Width = unsetLen;
            pLayer->m_Height = unsetLen;
            pLayer->m_bSizeCoverOrContain = 0;
        }
    } else if (symParsedName == g_SymBackgroundRepeat) {
        const char* pchCur = pchString;
        CUtlVector<CBackgroundImageRepeat> vecRepeats;
        while (*pchCur) {
            CBackgroundImageRepeat repeat = { 0, 0 };
            if (!repeat.BParse(pchCur, &pchCur)) {
                return false;
            }
            UtlVectorAddToTail(vecRepeats, repeat);
            if (!BSkipStyleComma(pchCur, &pchCur)) {
                pchCur = SkipStyleWhitespace(pchCur);
                if (*pchCur != '\0') {
                    return false;
                }
            }
        }
        if (vecRepeats.Count() == 0) {
            return false;
        }
        for (int i = 0; i < vecRepeats.Count(); ++i) {
            if (m_vecLayers.Count() < i + 1) {
                AddLayer();
            }
            m_vecLayers[i]->m_Repeat = vecRepeats[i];
        }
        CBackgroundImageRepeat defaultRepeat = { 0, 0 };
        for (int i = vecRepeats.Count(); i < m_vecLayers.Count(); ++i) {
            m_vecLayers[i]->m_Repeat = defaultRepeat;
        }
    } else {
        return false;
    }

    for (int i = m_vecLayers.Count() - 1; i >= 0; --i) {
        CBackgroundImageLayer* pLayer = m_vecLayers[i];
        if (pLayer->m_nLoadState == 0 && !pLayer->m_Position.BIsSet() && pLayer->m_Width.m_eUnits == 0 &&
            pLayer->m_Height.m_eUnits == 0 && !pLayer->m_Repeat.BIsSet()) {
            m_vecLayers.Remove(i);
            delete pLayer;
            break;
        }
    }
    return true;
}

} // namespace panorama
