// src: RTTI (.?AVCMoviePlayer@panorama@@, vtable client.dll:0xccf8e0 slot 25 @ 0xb56660),
//      str "controls" @ 0xccfcd0, "disableactivatepause" @ 0xccfce0, "controlsnotfullscreen" @ 0xccfcf8,
//      "title" @ 0xd39320, "off" @ 0xe4ebb8, "onload" @ 0xcbe56c, "onfocus" @ 0xcbe718,
//      "default" @ 0xd00b98, "stream" @ 0xccfb6c, "buffer-async" @ 0xccfb78, "buffer-sync" @ 0xccfb88,
//      "none" @ 0xd1bf00, "minimal" @ 0xccfcc0, "full" @ 0xccfcc8,
//      imp:tier0.dll!V_stricmp_fast.
// panorama::CMoviePlayer::BSetProperties (client.dll:0xb56660, 1589 B across 3 chunks).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/lazy_symbol.h"
#include "source2/panorama/movie_player.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

bool ParseBoolString(const char* pchValue, bool* pbValue); // src: client.dll:0xb3bdc0

namespace panorama {

extern CLazyPanoramaSymbol g_symAutoPlay;  // src: client.dll:0x1123588
extern CLazyPanoramaSymbol g_symBuffering; // src: client.dll:0x112358c
extern CLazyPanoramaSymbol g_symRepeat;    // src: client.dll:0x1123590
extern CLazyPanoramaSymbol g_symSrc;       // src: client.dll:0x1123594
extern CLazyPanoramaSymbol g_symMuted;     // src: client.dll:0x1123598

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

static int ParseControlsMode(const char* pchValue) {
    if (V_stricmp_fast(pchValue, "none") == 0)
        return 0;
    if (V_stricmp_fast(pchValue, "minimal") == 0)
        return 1;
    if (V_stricmp_fast(pchValue, "full") == 0)
        return 2;
    return 3;
}

// client.dll:0xb56660 (1589 B)
bool CMoviePlayer::BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) {
    if (m_bLoadingLayout)
        return true;

    static CPanoramaSymbol symControls("controls");
    static CPanoramaSymbol symDisableActivatePause("disableactivatepause");
    static CPanoramaSymbol symControlsNotFullscreen("controlsnotfullscreen");
    static CPanoramaSymbol symTitle("title");

    bool bRet = true;
    int eLoadMode = 0;
    const char* pchSrc = nullptr;

    for (int i = 0; i < vecProperties.Count(); ++i) {
        const ParsedPanelProperty_t& prop = vecProperties[i];
        if (prop.m_Name == g_symAutoPlay.Get()) {
            bool bOk = ParseAutoPlayMode(prop.m_pchValue, m_nAutoPlay);
            bRet = bOk ? bRet : false;
        } else if (prop.m_Name == g_symBuffering.Get()) {
            bool bOk = ParseLoadMode(prop.m_pchValue, eLoadMode);
            bRet = bOk ? bRet : false;
        } else if (prop.m_Name == symControls) {
            m_eControlState = ParseControlsMode(prop.m_pchValue);
            bRet = (m_eControlState != 3) ? bRet : false;
        } else if (prop.m_Name == g_symRepeat.Get()) {
            bool bRepeat = false;
            if (ParseBoolString(prop.m_pchValue, &bRepeat)) {
                m_pMoviePanel->SetRepeat(bRepeat);
            } else {
                bRet = false;
            }
        } else if (prop.m_Name == g_symMuted.Get()) {
            bool bMuted = false;
            if (ParseBoolString(prop.m_pchValue, &bMuted)) {
                m_pMoviePanel->SetMuted(bMuted);
            } else {
                bRet = false;
            }
        } else if (prop.m_Name == g_symSrc.Get()) {
            pchSrc = prop.m_pchValue;
        } else if (prop.m_Name == symControlsNotFullscreen) {
            if (!ParseBoolString(prop.m_pchValue, &m_bPinControlsWindowed))
                bRet = false;
        } else if (prop.m_Name == symDisableActivatePause) {
            if (!ParseBoolString(prop.m_pchValue, &m_bIgnoreSpaceKey))
                bRet = false;
        } else if (prop.m_Name == symTitle) {
            m_pPlaybackTitle->SetText(prop.m_pchValue, 0);
        } else {
            if (!BSetProperty(prop.m_Name, prop.m_pchValue))
                bRet = false;
        }
    }

    if (pchSrc != nullptr) {
        SetMovie(pchSrc, eLoadMode);
    }

    SetControls(m_eControlState);
    return bRet;
}

} // namespace panorama
