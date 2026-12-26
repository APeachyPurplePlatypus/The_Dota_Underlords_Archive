// src: disasm server.dll:0xb0e5b0 / client.dll:0xa41300 (945 B x2) and server.dll:0xb0e970 / client.dll:0xa416c0
//      (871 B x2); str "left_edge", "right_edge", "type", "zero_value", "time", "value", "curvetype", "bezier",
//      "unified", "unweighted", "in", "out", "deg", "weight".
//      guess: class and method names, except where the public SDK has them.

#include "source2/choreo_scene_loaders.h"

int Interpolator_CurveTypeForName(const char* pszName); // src: server.dll:0xa56850, public SDK interpolatortypes.h

static inline uint32_t MurmurHash2LowerCaseStatic(const char* pString, int len, uint32_t nSeed) {
    const uint32_t m = 0x5bd1e995u;
    const int r = 24;
    uint32_t h = nSeed ^ static_cast<uint32_t>(len);
    const char* data = pString;
    auto toLower = [](char c) -> unsigned char {
        return (static_cast<unsigned char>(c - 'A') <= 25) ? static_cast<unsigned char>(c + 32)
                                                           : static_cast<unsigned char>(c);
    };
    while (len >= 4) {
        uint32_t k = static_cast<uint32_t>(toLower(data[0])) |
                     (static_cast<uint32_t>(toLower(data[1])) << 8) |
                     (static_cast<uint32_t>(toLower(data[2])) << 16) |
                     (static_cast<uint32_t>(toLower(data[3])) << 24);
        k *= m;
        k ^= k >> r;
        k *= m;
        h *= m;
        h ^= k;
        data += 4;
        len -= 4;
    }
    switch (len) {
    case 3:
        h ^= static_cast<uint32_t>(toLower(data[2])) << 16;
    case 2:
        h ^= static_cast<uint32_t>(toLower(data[1])) << 8;
    case 1:
        h ^= static_cast<uint32_t>(toLower(data[0]));
        h *= m;
    }
    h ^= h >> 13;
    h *= m;
    h ^= h >> 15;
    return h;
}

// src: guess - parses a KV3 curve sample entry into RampSamples_t (server.dll:0xb0e970 / client.dll:0xa416c0)
void ParseKV3CurveSample(KeyValues3* pSampleKV, RampSamples_t& samples, bool bAbsoluteTime, float flTimeScale) {
    float flTime = pSampleKV->GetMemberFloat(CKV3MemberName(0x964485cc, "time"), 0.0f);
    float flValue = pSampleKV->GetMemberFloat(CKV3MemberName(0x25d0527c, "value"), 0.0f);
    if (!bAbsoluteTime) {
        flTime *= flTimeScale;
    }

    CurveSample_t sample(flTime, flValue);

    if (KeyValues3* pCurveType = pSampleKV->FindMemberStatic(0x44537ba6, "curvetype")) {
        sample.m_nCurveType = Interpolator_CurveTypeForName(pCurveType->GetString(""));
    }

    if (KeyValues3* pBezier = pSampleKV->FindMemberStatic(MurmurHash2LowerCaseStatic("bezier", 6, 0x31415926u), "bezier")) {
        BezierTangents_t bezier;
        bezier.m_bUnified = pBezier->GetMemberBool(CKV3MemberName(0xf3c414cd, "unified"), false);
        bezier.m_bUnweighted = pBezier->GetMemberBool(CKV3MemberName(0x9307dc51, "unweighted"), false);

        for (int i = 0; i < 2; i++) {
            const char* pszSide = (i == 0) ? "in" : "out";
            uint32_t nHash = 0;
            if (pszSide && pszSide[0]) {
                nHash = MakeKV3StringToken(pszSide);
            }
            int nBucket = -1;
            if (KeyValues3* pSide = pBezier->FindMember(CKV3MemberName(nHash, pszSide), &nBucket)) {
                float flDeg = pSide->GetMemberFloat(CKV3MemberName(0xf5f2662b, "deg"), 0.0f);
                float flWeight = pSide->GetMemberFloat(CKV3MemberName(0x83de7558, "weight"), 0.0f);
                if (i == 0) {
                    bezier.m_flInSlope = flDeg;
                    bezier.m_flInWeight = flWeight;
                } else {
                    bezier.m_flOutSlope = flDeg;
                    bezier.m_flOutWeight = flWeight;
                }
            }
        }

        sample.m_nBezier = samples.m_Beziers.AddToTail(bezier);
    }

    samples.m_Samples.AddToTail(sample);
}

static inline KeyValues3* FindMemberRuntime(KeyValues3* pKV, const char* pszMemberName) {
    uint32_t nHash = 0;
    if (pszMemberName && pszMemberName[0]) {
        nHash = MakeKV3StringToken(pszMemberName);
    }
    int nBucket = -1;
    return pKV->FindMember(CKV3MemberName(nHash, pszMemberName), &nBucket);
}

void CChoreoSceneKV3Loader::LoadCurve(KeyValues3* pRoot, CCurveData* pCurve, const char* pszMemberName) {
    pCurve->RemoveAllSamples();

    if (KeyValues3* pLeftEdge = pRoot->FindMemberStatic(0x90e54be0, "left_edge")) {
        pCurve->GetEdgeInfo(0)->m_bActive = true;
        pCurve->GetEdgeInfo(0)->m_CurveType = Interpolator_CurveTypeForName(
            pLeftEdge->GetMemberStringRaw(CKV3MemberName(0x1cf1719c, "type"), ""));
        pCurve->GetEdgeInfo(0)->m_flZeroPos = pLeftEdge->GetMemberFloat(
            CKV3MemberName(0x405599e2, "zero_value"), 0.0f);
    }

    if (KeyValues3* pRightEdge = pRoot->FindMemberStatic(0x46f0e2ce, "right_edge")) {
        pCurve->GetEdgeInfo(1)->m_bActive = true;
        pCurve->GetEdgeInfo(1)->m_CurveType = Interpolator_CurveTypeForName(
            pRightEdge->GetMemberStringRaw(CKV3MemberName(0x1cf1719c, "type"), ""));
        pCurve->GetEdgeInfo(1)->m_flZeroPos = pRightEdge->GetMemberFloat(
            CKV3MemberName(0x405599e2, "zero_value"), 0.0f);
    }

    if (KeyValues3* pSamples = FindMemberRuntime(pRoot, pszMemberName)) {
        int nSamples = pSamples->GetArrayElementCount();
        for (int i = 0; i < nSamples; i++) {
            KeyValues3* pSampleKV = pSamples->GetArrayElementChecked(i);
            RampSamples_t samples;
            ParseKV3CurveSample(pSampleKV, samples, true, 0.0f);
            for (int j = 0; j < samples.m_Samples.Count(); j++) {
                CurveSample_t sample(samples.m_Samples[j]);
                const BezierTangents_t* pBezier;
                int nBezier = sample.m_nBezier;
                if (nBezier != CurveSample_t::NO_BEZIER) {
                    sample.m_nBezier = CurveSample_t::NO_BEZIER;
                    pBezier = &samples.m_Beziers[nBezier];
                } else {
                    pBezier = nullptr;
                }
                pCurve->AddSample(sample, pBezier);
            }
        }
    }

    pCurve->Resort();
}
