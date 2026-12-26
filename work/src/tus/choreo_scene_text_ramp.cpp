// server.dll:0xb11e90 (896 B), 0xb12210 (783 B): the ramps of the old text form of a choreo scene
// src: public Source SDK 2013 game/shared/choreoscene.cpp (CCurveData::Parse / CChoreoScene::ParseRamp); strings "leftedge", "rightedge", "bezier"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "source2/choreo_scene_loaders.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // imp:tier0.dll
int Interpolator_CurveTypeForName(const char* pszName); // src: server.dll:0xa56850, public SDK interpolatortypes.h

void CChoreoSceneTextLoader::ParseRampSample(RampSamples_t& samples, bool bAbsoluteTime, float flTimeScale) {
    float flTime = static_cast<float>(atof(m_Tokenizer.CurrentToken()));
    m_Tokenizer.GetToken(false);
    float flValue = static_cast<float>(atof(m_Tokenizer.CurrentToken()));
    if (!bAbsoluteTime)
        flTime *= flTimeScale;

    CurveSample_t sample(flTime, flValue);
    while (m_Tokenizer.TokenAvailable()) {
        m_Tokenizer.GetToken(false);
        if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "bezier")) {
            CUtlString strBezier;
            m_Tokenizer.GetToken(false);
            while (true) {
                m_Tokenizer.GetToken(true);
                if (static_cast<int>(strlen(m_Tokenizer.CurrentToken())) <= 0) {
                    m_Tokenizer.Error("expecting ramp data\n");
                    break;
                }
                if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "}"))
                    break;
                strBezier += m_Tokenizer.CurrentToken();
                strBezier += " ";
            }
            strBezier.TrimRight();

            BezierTangents_t bezier;
            if (bezier.Parse(strBezier))
                sample.m_nBezier = samples.m_Beziers.AddToTail(bezier);
        } else {
            sample.m_nCurveType = Interpolator_CurveTypeForName(m_Tokenizer.CurrentToken());
        }
    }
    samples.m_Samples.AddToTail(sample);
}

void CChoreoSceneTextLoader::ParseRamp(CCurveData* pRamp) {
    pRamp->RemoveAllSamples();
    m_Tokenizer.GetToken(true);

    if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "leftedge")) {
        CurveEdgeInfo_t* pEdge = pRamp->GetEdgeInfo(0);
        m_Tokenizer.GetToken(false);
        pEdge->m_bActive = true;
        pEdge->m_CurveType = Interpolator_CurveTypeForName(m_Tokenizer.CurrentToken());
        m_Tokenizer.GetToken(false);
        pEdge->m_flZeroPos = static_cast<float>(atof(m_Tokenizer.CurrentToken()));
        m_Tokenizer.GetToken(true);
    }
    if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "rightedge")) {
        CurveEdgeInfo_t* pEdge = pRamp->GetEdgeInfo(1);
        m_Tokenizer.GetToken(false);
        pEdge->m_bActive = true;
        pEdge->m_CurveType = Interpolator_CurveTypeForName(m_Tokenizer.CurrentToken());
        m_Tokenizer.GetToken(false);
        pEdge->m_flZeroPos = static_cast<float>(atof(m_Tokenizer.CurrentToken()));
        m_Tokenizer.GetToken(true);
    }
    if (V_stricmp_fast(m_Tokenizer.CurrentToken(), "{"))
        m_Tokenizer.Error("expecting {\n");

    while (true) {
        m_Tokenizer.GetToken(true);
        if (static_cast<int>(strlen(m_Tokenizer.CurrentToken())) <= 0) {
            m_Tokenizer.Error("expecting ramp data\n");
            break;
        }
        if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "}"))
            break;

        RampSamples_t samples;
        ParseRampSample(samples, true, 0.0f);
        for (int i = 0; i < samples.m_Samples.Count(); i++) {
            CurveSample_t sample(samples.m_Samples[i]);
            const BezierTangents_t* pBezier;
            int nBezier = sample.m_nBezier;
            if (nBezier != CurveSample_t::NO_BEZIER) {
                sample.m_nBezier = CurveSample_t::NO_BEZIER;
                pBezier = &samples.m_Beziers[nBezier];
            } else {
                pBezier = nullptr;
            }
            pRamp->AddSample(sample, pBezier);
        }
    }
    pRamp->Resort();
}
