#pragma once
// src: str "CSceneTokenProcessor::Error:  %s in '%s' ..." (server.dll:0xb142e0), "%s restored from text format, should be
//      converted to keyvalues3 text format using sceneimagebuilder" (server.dll:0xb0f040 / client.dll:0xa41d90); public
//      Source SDK 2013 game/shared/choreoscene.cpp (CSceneTokenProcessor). The older descriptions of the token object are
//      tier1_kv3_helpers_p22.h (CCommandLineTokenParser) and server.dll/include/w219_scene_token_processor.h.

#include <stddef.h>
#include <stdint.h>

#include "choreo_curve_sample.h"
#include "choreo_scene.h"
#include "tier1/kv3.h"
#include "tier1/utlbuffer.h"
#include "tier1/utlstring.h"

class CSceneTokenProcessor {
public:
    CSceneTokenProcessor(); // src: server.dll:0xb14280

    // public SDK names, but for HasError
    const char* CurrentToken() const;       // src: server.dll:0x865100
    bool GetToken(bool bCrossLine);         // src: server.dll:0xb143f0
    bool TokenAvailable();                  // src: server.dll:0xb14550
    void Error(const char* pszFormat, ...); // src: server.dll:0xb142e0
    bool HasError() const;                  // src: server.dll:0xb142d0 guess: name
    void SetFilename(const char* pszFileName); // src: server.dll:0xb14540 guess: name

private:
    const char* ParseNextToken(const char* data);

public:
    const char* m_pBuffer;      // +0x000
    const char* m_pBufferStart; // +0x008
    char m_szToken[1024];       // +0x010
    size_t m_nCurrentOffset;    // +0x410
    char m_BreakSet[256];       // +0x418 characterset_t of the public SDK
    CUtlString m_strFilename;   // +0x518 released through CUtlString (server.dll:0xb0f117)
    bool m_bError;              // +0x520
};
static_assert(offsetof(CSceneTokenProcessor, m_strFilename) == 0x518, "CSceneTokenProcessor::m_strFilename");

// guess: names. The samples of one ramp line and the bezier tangents they refer to
struct RampSamples_t {
    CUtlVector<CurveSample_t> m_Samples;     // +0x00
    CUtlVector<BezierTangents_t> m_Beziers;  // +0x18
};

// guess: name. Fills a scene from the old text form
class CChoreoSceneTextLoader {
public:
    explicit CChoreoSceneTextLoader(CChoreoScene* pScene);          // src: server.dll:0xb11b50
    bool Load(const CUtlBuffer& buffer, const char* pszFileName);   // src: server.dll:0xb14240

private:
    // public SDK names (static members of CChoreoScene there, with the token processor and the scene as arguments)
    bool ParseFromBuffer(const char* pszFileName);                  // src: server.dll:0xb13e20
    CChoreoActor* ParseActor();                                     // src: server.dll:0xb11b70
    CChoreoEvent* ParseEvent(CChoreoActor* pActor, CChoreoChannel* pChannel); // src: server.dll:0xb12520
    void ParseRamp(CCurveData* pRamp);                              // src: server.dll:0xb11e90
    void ParseRampSample(RampSamples_t& samples, bool bAbsoluteTime, float flTimeScale); // src: server.dll:0xb12210 guess: name
    void ParseScaleSettings();                                      // src: server.dll:0xb140f0

    CChoreoScene* m_pScene;            // +0x000
    CSceneTokenProcessor m_Tokenizer;  // +0x008
};
static_assert(sizeof(CChoreoSceneTextLoader) == 0x530, "CChoreoSceneTextLoader size");

// guess: name. Fills a scene from its KeyValues3 form
class CChoreoSceneKV3Loader {
public:
    bool LoadScene(KeyValues3* pRoot);                                  // src: server.dll:0xb0edc0
    bool LoadFromBuffer(CUtlBuffer& buffer, const char* pszFileName);   // src: client.dll:0xa41d90
    bool LoadFromText(const char* pszText, const char* pszFileName);    // src: server.dll:0xb0f040

private:
    void LoadEvent(KeyValues3* pEvent, CChoreoActor* pActor, CChoreoChannel* pChannel);          // src: server.dll:0xb0d070
    void LoadActors(KeyValues3* pRoot);                                                           // src: server.dll:0xb0cd60
    void LoadCurve(KeyValues3* pRoot, CCurveData* pCurve, const char* pszMemberName);              // src: server.dll:0xb0e5b0

    CChoreoScene* m_pScene; // +0x00
};
