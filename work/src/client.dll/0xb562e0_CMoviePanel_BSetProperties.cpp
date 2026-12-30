// src: RTTI (.?AVCMoviePanel@panorama@@, vtable client.dll:0xccf3e0 slot 25 @ 0xb562e0),
//      str "off" @ 0xe4ebb8, "onload" @ 0xcbe56c, "onfocus" @ 0xcbe718,
//      "default" @ 0xd00b98, "stream" @ 0xccfb6c, "buffer-async" @ 0xccfb78, "buffer-sync" @ 0xccfb88,
//      imp:tier0.dll!V_stricmp_fast.
// panorama::CMoviePanel::BSetProperties (client.dll:0xb562e0, 890 B).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/lazy_symbol.h"
#include "source2/panorama/movie_player.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

bool ParseBoolString(const char* pchValue, bool* pbValue);                         // src: client.dll:0xb3bdc0
bool BParseStyleFloat(float* pOut, const char* pszText, const char** ppEnd);       // src: client.dll:0xb3a290

namespace panorama {

extern CLazyPanoramaSymbol g_symAutoPlay;  // src: client.dll:0x1123588
extern CLazyPanoramaSymbol g_symBuffering; // src: client.dll:0x112358c
extern CLazyPanoramaSymbol g_symRepeat;    // src: client.dll:0x1123590
extern CLazyPanoramaSymbol g_symSrc;       // src: client.dll:0x1123594
extern CLazyPanoramaSymbol g_symMuted;     // src: client.dll:0x1123598
extern CLazyPanoramaSymbol g_symVolume;    // src: client.dll:0x112359c

static bool ParseAutoPlayMode(const char* pchValue, int32_t& nOutMode) {
    nOutMode = 0;
    if (V_stricmp_fast(pchValue, "off") == 0) {
        nOutMode = 0;
        return true;
    }
    if (V_stricmp_fast(pchValue, "onload") == 0) {
        nOutMode = 1;
        return true;
    }
    if (V_stricmp_fast(pchValue, "onfocus") == 0) {
        nOutMode = 2;
        return true;
    }
    return false;
}

static bool ParseLoadMode(const char* pchValue, int& nOutMode) {
    if (V_stricmp_fast(pchValue, "default") == 0) {
        nOutMode = 0;
        return true;
    }
    if (V_stricmp_fast(pchValue, "stream") == 0) {
        nOutMode = 1;
        return true;
    }
    if (V_stricmp_fast(pchValue, "buffer-async") == 0) {
        nOutMode = 2;
        return true;
    }
    if (V_stricmp_fast(pchValue, "buffer-sync") == 0) {
        nOutMode = 3;
        return true;
    }
    return false;
}

// client.dll:0xb562e0 (890 B)
bool CMoviePanel::BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) {
    bool bRet = true;
    int eLoadMode = 0;
    const char* pchSrc = nullptr;

    for (const ParsedPanelProperty_t& prop : vecProperties) {
        if (prop.m_Name == g_symAutoPlay.Get()) {
            bool bOk = ParseAutoPlayMode(prop.m_pchValue, m_nAutoPlay);
            bRet = bOk ? bRet : false;
        } else if (prop.m_Name == g_symBuffering.Get()) {
            bool bOk = ParseLoadMode(prop.m_pchValue, eLoadMode);
            bRet = bOk ? bRet : false;
        } else if (prop.m_Name == g_symRepeat.Get()) {
            if (!ParseBoolString(prop.m_pchValue, &m_bRepeat))
                bRet = false;
        } else if (prop.m_Name == g_symMuted.Get()) {
            if (!ParseBoolString(prop.m_pchValue, &m_bMuted))
                bRet = false;
        } else if (prop.m_Name == g_symVolume.Get()) {
            if (!BParseStyleFloat(&m_flVolume, prop.m_pchValue, nullptr))
                bRet = false;
        } else if (prop.m_Name == g_symSrc.Get()) {
            pchSrc = prop.m_pchValue;
        }
    }

    if (pchSrc != nullptr) {
        SetMovie(pchSrc, eLoadMode);
    }

    if (!CPanel2D::BSetProperties(vecProperties))
        bRet = false;
    return bRet;
}

} // namespace panorama
