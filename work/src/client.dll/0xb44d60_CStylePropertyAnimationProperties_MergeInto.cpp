// src: RTTI .?AVCStylePropertyAnimationProperties@panorama@@ (vtable client.dll:0xcc8748 slots 1 and 6); str "none", "infinite"
// Recorded here: MergeInto (0xb44d60) only. The parser BSetFromString (0xb44f30) does NOT match yet (1465 of 1776 B): shipped expands
// AddToTail(const T&) for the animation entry, ours calls it. It stands here because it is the real neighbour of MergeInto in the class
// file and the second user of EnsureCapacity: with its use the function is called (0xb44df5 -> 0xb528b0), without it MergeInto
// expands it (539 of 450 B).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#include "include/w168_panorama_transition.h"

extern "C" __declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: imp:tier0.dll!_V_strnicmp_fast

namespace panorama {

const char* SkipStyleWhitespace(const char* psz);                                                // src: client.dll:0xb3ddd0
bool BSkipStyleComma(const char* pchText, const char** ppchEnd);                                 // src: client.dll:0xb3c810
bool BParseStyleToken(char* pszOut, int nOutSize, const char* pszText, const char** ppEnd);      // src: client.dll:0xb39330
bool BParseStyleTime(double* pflTime, const char* pchText, const char** ppchEnd);                // src: client.dll:0xb3add0
bool BParseTimingFunction(uint8_t* peTimingFunction, CubicBezierCurve_t* pCurve, const char* pchText, const char** ppchEnd); // src: client.dll:0xb3af40 guess: name
bool BParseEnumKeyword16(uint16_t* pOut, const char* pszText, const char** ppEnd);               // src: client.dll:0xb394f0
bool BParseStyleFloat(float* pflValue, const char* pchText, const char** ppchEnd);               // src: client.dll:0xb3a290
bool BParseAnimationDirection(uint8_t* pOut, const char* pszText, const char** ppEnd);           // src: client.dll:0xb33af0

extern CStyleSymbol g_SymAnimation;               // src: client.dll:0x1122587
extern CStyleSymbol g_SymAnimationName;           // src: client.dll:0x11231dc
extern CStyleSymbol g_SymAnimationDuration;       // src: client.dll:0x1122585
extern CStyleSymbol g_SymAnimationDelay;          // src: client.dll:0x11226db
extern CStyleSymbol g_SymAnimationTimingFunction; // src: client.dll:0x1122b08
extern CStyleSymbol g_SymAnimationIterationCount; // src: client.dll:0x1122117
extern CStyleSymbol g_SymAnimationDirection;      // src: client.dll:0x11228c0

// The copy is client.dll:0xb4f120.
inline bool BParseAnimationIterationCount(float* pOut, const char* pszText, const char** ppEnd) {
    pszText = SkipStyleWhitespace(pszText);
    if (_V_strnicmp_fast(pszText, "infinite", 8) == 0) {
        *pOut = FLT_MAX;
        if (ppEnd)
            *ppEnd = pszText + 8;
        return true;
    }
    return BParseStyleFloat(pOut, pszText, ppEnd);
}

// The list form of BParseMemberList for animation names. guess: name
static inline bool BParseNameList(CUtlVector<CPanoramaSymbol>* pvecNames, const char* pchText) {
    while (*pchText) {
        CPanoramaSymbol symName;
        symName.m_nId = 0xffff;
        if (!BParseEnumKeyword16(&symName.m_nId, pchText, &pchText))
            return false;
        pvecNames->AddToTail(symName);
        if (!BSkipStyleComma(pchText, &pchText)) {
            pchText = SkipStyleWhitespace(pchText);
            if (*pchText)
                return false;
        }
    }
    return true;
}

// client.dll:0xb44d60 (450 B)
void CStylePropertyAnimationProperties::MergeInto(CStyleProperty* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId)
        return;
    CStylePropertyAnimationProperties* pAnimations = static_cast<CStylePropertyAnimationProperties*>(pTarget);
    if (m_bImportant)
        pAnimations->m_bImportant = true;
    if (pAnimations->m_bNone)
        return;
    if (m_bNone && (pAnimations->m_vecAnimations.Count() == 0 || pAnimations->m_vecAnimations[0].m_symName.m_nId == 0xffff)) {
        pAnimations->m_vecAnimations.RemoveAll();
        pAnimations->m_bNone = true;
        return;
    }

    // A target with animations of its own keeps its number of entries.
    const bool bHasAnimations = pAnimations->m_vecAnimations.Count() > 0 ? pAnimations->m_vecAnimations[0].m_symName.m_nId != 0xffff : false;
    if (!bHasAnimations) {
        pAnimations->m_vecAnimations.EnsureCapacity(m_vecAnimations.Count());
        for (int i = pAnimations->m_vecAnimations.Count(); i < m_vecAnimations.Count(); i++)
            pAnimations->AddEntry();
    }

    for (int i = 0; i < m_vecAnimations.Count(); i++) {
        if (bHasAnimations && pAnimations->m_vecAnimations.Count() <= i)
            break;
        AnimationProperties_t& target = pAnimations->m_vecAnimations[i];
        const AnimationProperties_t& source = m_vecAnimations[i];
        if (target.m_symName.m_nId == 0xffff)
            target.m_symName = source.m_symName;
        if (target.m_flDuration == k_flUnsetSeconds)
            target.m_flDuration = source.m_flDuration;
        if (target.m_eTimingFunction == k_EAnimationTimingFunctionUnset) {
            target.m_eTimingFunction = source.m_eTimingFunction;
            for (int j = 0; j < 4; j++)
                target.m_curve.m_vecPoints[j] = source.m_curve.m_vecPoints[j];
        }
        if (target.m_flDelay == k_flUnsetSeconds)
            target.m_flDelay = source.m_flDelay;
        if (target.m_eDirection == 0)
            target.m_eDirection = source.m_eDirection;
        if (target.m_flIterationCount == FLT_MIN)
            target.m_flIterationCount = source.m_flIterationCount;
    }
}

// client.dll:0xb44f30
bool CStylePropertyAnimationProperties::BSetFromString(CStyleSymbol symParsedName, const char* pchString) {
    static CPanoramaSymbol s_symNone("none");

    if (symParsedName.m_nId == g_SymAnimation.m_nId) {
        m_vecAnimations.RemoveAll();
        m_bNone = false;
        {
            char rgchToken[128];
            const char* pchNext = pchString;
            if (BParseStyleToken(rgchToken, sizeof(rgchToken), pchNext, &pchNext) && CPanoramaSymbol(rgchToken) == s_symNone) {
                m_bNone = true;
                pchNext = SkipStyleWhitespace(pchNext);
                return *pchNext == '\0';
            }
        }
        while (*pchString) {
            AnimationProperties_t animation;
            char rgchName[128];
            if (!BParseStyleToken(rgchName, sizeof(rgchName), pchString, &pchString))
                return false;
            animation.m_symName = CPanoramaSymbol(rgchName);
            if (animation.m_symName == s_symNone)
                return false;
            if (!BParseStyleTime(&animation.m_flDuration, pchString, &pchString))
                return false;
            if (!BParseTimingFunction(&animation.m_eTimingFunction, &animation.m_curve, pchString, &pchString))
                return false;
            if (!BParseStyleTime(&animation.m_flDelay, pchString, &pchString))
                return false;
            if (!BParseAnimationIterationCount(&animation.m_flIterationCount, pchString, &pchString))
                return false;
            if (!BParseAnimationDirection(&animation.m_eDirection, pchString, &pchString))
                return false;
            m_vecAnimations.AddToTail(animation);
            if (!BSkipStyleComma(pchString, &pchString)) {
                pchString = SkipStyleWhitespace(pchString);
                return *pchString == '\0';
            }
        }
        return true;
    }
    if (symParsedName.m_nId == g_SymAnimationName.m_nId) {
        CUtlVector<CPanoramaSymbol> vecNames;
        if (!BParseNameList(&vecNames, pchString))
            return false;
        if (vecNames.Count() == 1 && vecNames[0] == s_symNone) {
            m_bNone = true;
            return true;
        }
        if (m_vecAnimations.Count() > vecNames.Count())
            return false;
        m_vecAnimations.EnsureCapacity(vecNames.Count());
        for (int i = 0; i < vecNames.Count(); i++) {
            if (vecNames[i] == s_symNone)
                return false;
            if (m_vecAnimations.Count() <= i)
                AddEntry();
            m_vecAnimations[i].m_symName = vecNames[i];
        }
        return true;
    }
    if (symParsedName.m_nId == g_SymAnimationDuration.m_nId)
        return BParseMemberList(&AnimationProperties_t::m_flDuration, &BParseStyleTime, pchString);
    if (symParsedName.m_nId == g_SymAnimationDelay.m_nId)
        return BParseMemberList(&AnimationProperties_t::m_flDelay, &BParseStyleTime, pchString);
    if (symParsedName.m_nId == g_SymAnimationTimingFunction.m_nId)
        return BParseTimingFunctions(&BParseTimingFunction, pchString);
    if (symParsedName.m_nId == g_SymAnimationIterationCount.m_nId)
        return BParseMemberList(&AnimationProperties_t::m_flIterationCount, &BParseAnimationIterationCount, pchString);
    if (symParsedName.m_nId == g_SymAnimationDirection.m_nId)
        return BParseMemberList(&AnimationProperties_t::m_eDirection, &BParseAnimationDirection, pchString);
    return false;
}

} // namespace panorama
