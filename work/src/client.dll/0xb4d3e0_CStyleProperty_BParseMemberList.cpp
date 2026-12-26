// src: called by the parsers of CStylePropertyAnimationProperties (client.dll:0xb44f30) and CStylePropertyTransitionProperties
//      (client.dll:0xb3e300), RTTI of both; one instance for each member type. The second argument is the offset of the member
//      the values belong to: a pointer to a data member. guess: function names
#include "include/w168_panorama_transition.h"

namespace panorama {

const char* SkipStyleWhitespace(const char* psz);                // src: client.dll:0xb3ddd0
bool BSkipStyleComma(const char* pchText, const char** ppchEnd); // src: client.dll:0xb3c810

// Reads a comma separated list, one value for each entry. Entries without a value take that of the entry in front of them.
template <class T>
bool CStylePropertyAnimationProperties::BParseMemberList(T AnimationProperties_t::*pMember, StyleValueParser_t<T> pfnParse,
                                                         const char* pchText) {
    CUtlVector<T> vecValues;
    const char* pchNext = pchText;
    while (*pchNext) {
        T value;
        if (!pfnParse(&value, pchNext, &pchNext))
            return false;
        vecValues.AddToTail(value);
        if (!BSkipStyleComma(pchNext, &pchNext)) {
            pchNext = SkipStyleWhitespace(pchNext);
            if (*pchNext)
                return false;
        }
    }
    if (vecValues.Count() == 0)
        return false;
    for (int i = 0; i < vecValues.Count(); ++i) {
        if (m_vecAnimations.Count() <= i)
            AddEntry();
        m_vecAnimations[i].*pMember = vecValues[i];
    }
    for (int i = vecValues.Count(); i < m_vecAnimations.Count(); ++i) {
        m_vecAnimations[i].*pMember = m_vecAnimations[i - 1].*pMember;
    }
    return true;
}

template <class T>
bool CStylePropertyTransitionProperties::BParseMemberList(T TransitionProperties_t::*pMember, StyleValueParser_t<T> pfnParse,
                                                          const char* pchText) {
    CUtlVector<T> vecValues;
    const char* pchNext = pchText;
    while (*pchNext) {
        T value;
        if (!pfnParse(&value, pchNext, &pchNext))
            return false;
        vecValues.AddToTail(value);
        if (!BSkipStyleComma(pchNext, &pchNext)) {
            pchNext = SkipStyleWhitespace(pchNext);
            if (*pchNext)
                return false;
        }
    }
    if (vecValues.Count() == 0)
        return false;
    for (int i = 0; i < vecValues.Count(); ++i) {
        if (m_vecTransitions.Count() <= i)
            AddEntry();
        m_vecTransitions[i].*pMember = vecValues[i];
    }
    for (int i = vecValues.Count(); i < m_vecTransitions.Count(); ++i) {
        m_vecTransitions[i].*pMember = m_vecTransitions[i - 1].*pMember;
    }
    return true;
}

// client.dll:0xb4d3e0 (animation-iteration-count)
template bool CStylePropertyAnimationProperties::BParseMemberList<float>(float AnimationProperties_t::*, StyleValueParser_t<float>, const char*);
// client.dll:0xb4d640 (animation-duration, animation-delay)
template bool CStylePropertyAnimationProperties::BParseMemberList<double>(double AnimationProperties_t::*, StyleValueParser_t<double>, const char*);
// client.dll:0xb4db00 (animation-direction)
template bool CStylePropertyAnimationProperties::BParseMemberList<uint8_t>(uint8_t AnimationProperties_t::*, StyleValueParser_t<uint8_t>, const char*);
// client.dll:0xb4d8a0 (transition-duration, transition-delay)
template bool CStylePropertyTransitionProperties::BParseMemberList<double>(double TransitionProperties_t::*, StyleValueParser_t<double>, const char*);

} // namespace panorama
