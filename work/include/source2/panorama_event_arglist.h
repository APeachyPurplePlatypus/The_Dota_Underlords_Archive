#pragma once
// src: str (all 26 unbound Panorama UI event arg-list builders in client.dll:0x093190..0xb2c5b0,
//           calling FormatUIEventArgTypes @ client.dll:0xaf5110 with exact type-name literals & RTTI typeid::name);
//      read-only source2/tier1_containers.h (CUtlString).
// Standalone Panorama UI event arg-type formatter helper (keeps panorama_event.h & tier1_containers.h read-only).

#include <stdint.h>
#include <typeinfo>

#include "source2/panorama/panorama_types.h" // ScrollBehavior_t, EPanelEventSource_t
#include "source2/tier1_containers.h"

extern CUtlString FormatUIEventArgTypes(const char** ppTypeNames, int nArgCount, const char* pszArgNames); // src: client.dll:0xaf5110

namespace panorama {

class IUIEvent;

template <typename T>
struct CUIEventArgTypeName {
    static const char* Get() { return typeid(T).name(); }
};

template <> struct CUIEventArgTypeName<bool> { static const char* Get() { return "bool"; } };
template <> struct CUIEventArgTypeName<uint8_t> { static const char* Get() { return "uint8"; } };
template <> struct CUIEventArgTypeName<int32_t> { static const char* Get() { return "int32"; } };
template <> struct CUIEventArgTypeName<uint32_t> { static const char* Get() { return "uint32"; } };
template <> struct CUIEventArgTypeName<uint64_t> { static const char* Get() { return "uint64"; } };
template <> struct CUIEventArgTypeName<float> { static const char* Get() { return "float"; } };
template <> struct CUIEventArgTypeName<const char*> { static const char* Get() { return "string"; } };
template <> struct CUIEventArgTypeName<IUIEvent*> { static const char* Get() { return "event"; } };
template <> struct CUIEventArgTypeName<EPanelEventSource_t> { static const char* Get() { return "paneleventsource"; } };
template <> struct CUIEventArgTypeName<ScrollBehavior_t> { static const char* Get() { return "scrollbehavior"; } };

template <typename T0>
CUtlString BuildUIEventArgList1(const char* pszArgNames) {
    const char* rgTypes[1] = {
        CUIEventArgTypeName<T0>::Get(),
    };
    return FormatUIEventArgTypes(rgTypes, 1, pszArgNames);
}

template <typename T0, typename T1>
CUtlString BuildUIEventArgList2(const char* pszArgNames) {
    const char* rgTypes[2] = {
        CUIEventArgTypeName<T0>::Get(),
        CUIEventArgTypeName<T1>::Get(),
    };
    return FormatUIEventArgTypes(rgTypes, 2, pszArgNames);
}

template <typename T0, typename T1, typename T2>
CUtlString BuildUIEventArgList3(const char* pszArgNames) {
    const char* rgTypes[3] = {
        CUIEventArgTypeName<T0>::Get(),
        CUIEventArgTypeName<T1>::Get(),
        CUIEventArgTypeName<T2>::Get(),
    };
    return FormatUIEventArgTypes(rgTypes, 3, pszArgNames);
}

} // namespace panorama
