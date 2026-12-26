// The old text form of a choreo scene.
// src: public Source SDK 2013 game/shared/choreoscene.cpp (CChoreoScene::ParseScaleSettings); strings at each function
#include <string.h>

#include "source2/choreo_scene_loaders.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);                // imp:tier0.dll
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLenInChars); // imp:tier0.dll
extern "C" __declspec(dllimport) int V_atoi(const char* str);                                       // imp:tier0.dll

// public SDK tier1/strtools.h
template <size_t maxLenInChars>
inline void V_strcpy_safe(char (&pDest)[maxLenInChars], const char* pSrc) {
    _V_strncpy(pDest, pSrc, static_cast<int>(maxLenInChars));
}

// server.dll:0xb140f0, client.dll:0xa488c0
void CChoreoSceneTextLoader::ParseScaleSettings() {
    m_Tokenizer.GetToken(true);
    if (V_stricmp_fast(m_Tokenizer.CurrentToken(), "{")) {
        m_Tokenizer.Error("expecting {\n");
    }

    while (!m_Tokenizer.HasError()) {
        m_Tokenizer.GetToken(true);
        if (static_cast<int>(strlen(m_Tokenizer.CurrentToken())) <= 0) {
            m_Tokenizer.Error("expecting scalesettings data\n");
            break;
        }

        if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "}")) {
            break;
        }

        char tool[256];
        V_strcpy_safe(tool, m_Tokenizer.CurrentToken());
        m_Tokenizer.GetToken(false);
        int tz = V_atoi(m_Tokenizer.CurrentToken());
        if (tz <= 0) {
            tz = 100;
        }
        m_pScene->SetTimeZoom(tool, tz);
    }
}
