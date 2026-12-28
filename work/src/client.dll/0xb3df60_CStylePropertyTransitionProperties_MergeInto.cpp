// src: RTTI .?AVCStylePropertyTransitionProperties@panorama@@ (vtable client.dll:0xcc4748 slots 1 and 6); str "!immediate", "none"
// MergeInto, AddEntry and the parser are in one source as in the original class file: with the two uses of EnsureCapacity the parser
// calls the copy client.dll:0xb52920 (0xb3e718).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#include <string.h>

#include "source2/panorama/iuiengine.h"
#include "include/w168_panorama_transition.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen); // src: imp:tier0.dll!_V_strncpy

namespace panorama {

const char* SkipStyleWhitespace(const char* psz);                                                                // src: client.dll:0xb3ddd0
bool BSkipStyleComma(const char* pchText, const char** ppchEnd);                                                 // src: client.dll:0xb3c810
bool BParseStyleToken(char* pszOut, int nOutSize, const char* pszText, const char** ppEnd);                      // src: client.dll:0xb39330
bool BParseStyleTime(double* pflTime, const char* pchText, const char** ppchEnd);                                // src: client.dll:0xb3add0
bool BParseTimingFunction(uint8_t* peTimingFunction, CubicBezierCurve_t* pCurve, const char* pchText, const char** ppchEnd); // src: client.dll:0xb3af40 guess: name
bool BParseEnumKeyword8(uint8_t* pOut, const char* pszText, const char** ppEnd);                                 // src: client.dll:0xb39400
bool StyleSymbolEquals(const CStyleSymbol& sym, const char* pchName);                                            // src: client.dll:0xbadca0 guess: name

extern CStyleSymbol g_SymTransition;               // src: client.dll:0x11228c6
extern CStyleSymbol g_SymTransitionProperty;       // src: client.dll:0x1122ba5
extern CStyleSymbol g_SymTransitionDuration;       // src: client.dll:0x1122dd4
extern CStyleSymbol g_SymTransitionDelay;          // src: client.dll:0x1121dae
extern CStyleSymbol g_SymTransitionTimingFunction; // src: client.dll:0x1121dac

// Cuts "!immediate" off the end of a value; false when text follows it. guess: name
static inline bool BParseImmediate(char* pchValue, bool* pbImmediate) {
    const char rgchImmediate[] = "!immediate";
    char* pchImmediate = strstr(pchValue, rgchImmediate);
    if (!pchImmediate) {
        if (pbImmediate)
            *pbImmediate = false;
        return true;
    }
    if (*SkipStyleWhitespace(pchImmediate + sizeof(rgchImmediate) - 1))
        return false;
    if (pbImmediate)
        *pbImmediate = true;
    *pchImmediate = '\0';
    return true;
}

// Expanded twice in client.dll:0xb3e300, at 0xb3e454 (property of an entry) and at 0xb3e760 (list of properties): the same seven
// calls, each time on a copy of the symbol that lives across the calls, which is what an argument passed by value gives. So it is one
// function called twice. guess: name
static inline bool BCanTransitionProperty(CStyleSymbol symProperty) {
    if (!UIEngine()->UIStyleFactory()->BRegisteredProperty(symProperty))
        return false;
    CStyleProperty* pProperty = UIEngine()->UIStyleFactory()->CreateStyleProperty(symProperty);
    if (!pProperty)
        return false;
    bool bCanTransition = pProperty->BCanTransition();
    UIEngine()->UIStyleFactory()->FreeStyleProperty(pProperty);
    return bCanTransition;
}

// The list form of BParseMemberList for property names; names that are not known are left out. guess: name
static inline bool BParseSymbolList(CUtlVector<CStyleSymbol>* pvecSymbols, const char* pchText) {
    while (*pchText) {
        CStyleSymbol sym;
        if (BParseEnumKeyword8(&sym.m_nId, pchText, &pchText))
            pvecSymbols->AddToTail(sym);
        if (!BSkipStyleComma(pchText, &pchText)) {
            pchText = SkipStyleWhitespace(pchText);
            if (*pchText)
                return false;
        }
    }
    return true;
}

// client.dll:0xb3df60 (921 B)
void CStylePropertyTransitionProperties::MergeInto(CStyleProperty* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId)
        return;
    CStylePropertyTransitionProperties* pTransitions = static_cast<CStylePropertyTransitionProperties*>(pTarget);
    if (m_bImportant)
        pTransitions->m_bImportant = true;

    // A target with properties of its own keeps its number of entries.
    const bool bHasProperties =
        pTransitions->m_vecTransitions.Count() > 0 ? pTransitions->m_vecTransitions[0].m_symProperty.m_nId != 0xff : false;
    if (!bHasProperties) {
        pTransitions->m_vecTransitions.EnsureCapacity(m_vecTransitions.Count());
        for (int i = pTransitions->m_vecTransitions.Count(); i < m_vecTransitions.Count(); i++)
            pTransitions->AddEntry();
    }

    for (int i = 0; i < m_vecTransitions.Count(); i++) {
        if (bHasProperties && pTransitions->m_vecTransitions.Count() <= i)
            break;
        TransitionProperties_t& target = pTransitions->m_vecTransitions[i];
        const TransitionProperties_t& source = m_vecTransitions[i];
        if (target.m_symProperty.m_nId == 0xff)
            target.m_symProperty.m_nId = source.m_symProperty.m_nId;
        if (target.m_flDuration == k_flUnsetSeconds)
            target.m_flDuration = source.m_flDuration;
        if (target.m_eTimingFunction == k_EAnimationTimingFunctionUnset) {
            target.m_eTimingFunction = source.m_eTimingFunction;
            for (int j = 0; j < 4; j++)
                target.m_curve.m_vecPoints[j] = source.m_curve.m_vecPoints[j];
        }
        if (target.m_flDelay == k_flUnsetSeconds)
            target.m_flDelay = source.m_flDelay;
    }

    if (!pTransitions->m_bImmediate)
        pTransitions->m_bImmediate = m_bImmediate;
}

// client.dll:0xb3e300 (1577 B)
bool CStylePropertyTransitionProperties::BSetFromString(CStyleSymbol symParsedName, const char* pchString) {
    char rgchValue[1024];
    _V_strncpy(rgchValue, pchString, sizeof(rgchValue));
    if (!BParseImmediate(rgchValue, m_bImmediate ? nullptr : &m_bImmediate))
        return false;

    pchString = rgchValue;
    if (symParsedName.m_nId == g_SymTransition.m_nId) {
        m_vecTransitions.RemoveAll();
        if (strcmp("none", rgchValue) == 0)
            return true;
        while (*pchString) {
            char rgchProperty[128];
            TransitionProperties_t transition;
            if (!BParseStyleToken(rgchProperty, sizeof(rgchProperty), pchString, &pchString))
                return false;
            transition.m_symProperty = ParseStylePropertyName(rgchProperty);
            if (!BCanTransitionProperty(transition.m_symProperty))
                continue;
            if (!BParseStyleTime(&transition.m_flDuration, pchString, &pchString))
                return false;
            if (!BParseTimingFunction(&transition.m_eTimingFunction, &transition.m_curve, pchString, &pchString))
                return false;
            if (!BParseStyleTime(&transition.m_flDelay, pchString, &pchString))
                return false;
            m_vecTransitions.AddToTail(transition);
            if (!BSkipStyleComma(pchString, &pchString)) {
                pchString = SkipStyleWhitespace(pchString);
                return *pchString == '\0';
            }
        }
        return true;
    }
    if (symParsedName.m_nId == g_SymTransitionProperty.m_nId) {
        CUtlVector<CStyleSymbol> vecProperties;
        if (!BParseSymbolList(&vecProperties, rgchValue))
            return false;
        if (m_vecTransitions.Count() > vecProperties.Count())
            return false;
        m_vecTransitions.EnsureCapacity(vecProperties.Count());
        int nTransitions = 0;
        for (int i = 0; i < vecProperties.Count(); i++) {
            if (StyleSymbolEquals(vecProperties[i], "none") || !BCanTransitionProperty(vecProperties[i]))
                continue;
            if (m_vecTransitions.Count() <= nTransitions)
                AddEntry();
            m_vecTransitions[nTransitions].m_symProperty.m_nId = vecProperties[i].m_nId;
            nTransitions++;
        }
        if (nTransitions < m_vecTransitions.Count())
            m_vecTransitions.SetCountNonDestructively(nTransitions);
        return true;
    }
    if (symParsedName.m_nId == g_SymTransitionDuration.m_nId)
        return BParseMemberList(&TransitionProperties_t::m_flDuration, &BParseStyleTime, rgchValue);
    if (symParsedName.m_nId == g_SymTransitionDelay.m_nId)
        return BParseMemberList(&TransitionProperties_t::m_flDelay, &BParseStyleTime, rgchValue);
    if (symParsedName.m_nId == g_SymTransitionTimingFunction.m_nId)
        return BParseTimingFunctions(&BParseTimingFunction, rgchValue);
    return false;
}

} // namespace panorama
