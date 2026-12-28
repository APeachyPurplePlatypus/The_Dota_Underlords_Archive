#pragma once
// The delegate maker for a class with two bases, handed on as the two pointers of the panorama headers.
// src: public SDK tier1/utldelegateimpl.h, the member function binding of tier1/utldelegate.h (UtlMakeDelegate in panorama_types.h takes
//      only the member pointers of a class with one base). The binding calls the probe client.dll:0x74420 (returns its object): with a
//      null object at client.dll:0xbaad9c and 0xbaadf8 (CBaseScrollBar), with the object of the destructor at client.dll:0xb02091,
//      0xb020d7, 0xb0211d, 0xb0215f and 0xb021a1 (CDebugger). guess: name
#include "../tier1/utldelegate.h"
#include "panorama_types.h"

namespace panorama {

template <class T, typename R, typename... Args>
inline CUtlAbstractDelegate MakeMultipleBaseDelegate(T* pObject, R (T::*pfnMethod)(Args...)) {
    union {
        void (utldelegate::GenericClass::*m_pfnBound)();
        void* m_pfnCode;
    } cast;
    void* pThis = utldelegate::SimplifyMemFunc<sizeof(pfnMethod)>::Convert(pObject, pfnMethod, cast.m_pfnBound);
    return CUtlAbstractDelegate(pThis, cast.m_pfnCode);
}

} // namespace panorama
