#pragma once
// src: client.dll:0x134d10, 0x147ff0 (FormatUIEventArgTypes with five type names), 0x134700 (four), 0x133af0 (six): the longer
//      members of the family in panorama_event_arglist.h.
#include "panorama_event_arglist.h"

namespace panorama {

template <typename T0, typename T1, typename T2, typename T3>
CUtlString BuildUIEventArgList4(const char* pszArgNames) {
    const char* rgTypes[4] = {
        CUIEventArgTypeName<T0>::Get(),
        CUIEventArgTypeName<T1>::Get(),
        CUIEventArgTypeName<T2>::Get(),
        CUIEventArgTypeName<T3>::Get(),
    };
    return FormatUIEventArgTypes(rgTypes, 4, pszArgNames);
}

template <typename T0, typename T1, typename T2, typename T3, typename T4>
CUtlString BuildUIEventArgList5(const char* pszArgNames) {
    const char* rgTypes[5] = {
        CUIEventArgTypeName<T0>::Get(),
        CUIEventArgTypeName<T1>::Get(),
        CUIEventArgTypeName<T2>::Get(),
        CUIEventArgTypeName<T3>::Get(),
        CUIEventArgTypeName<T4>::Get(),
    };
    return FormatUIEventArgTypes(rgTypes, 5, pszArgNames);
}

template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
CUtlString BuildUIEventArgList6(const char* pszArgNames) {
    const char* rgTypes[6] = {
        CUIEventArgTypeName<T0>::Get(),
        CUIEventArgTypeName<T1>::Get(),
        CUIEventArgTypeName<T2>::Get(),
        CUIEventArgTypeName<T3>::Get(),
        CUIEventArgTypeName<T4>::Get(),
        CUIEventArgTypeName<T5>::Get(),
    };
    return FormatUIEventArgTypes(rgTypes, 6, pszArgNames);
}

} // namespace panorama
