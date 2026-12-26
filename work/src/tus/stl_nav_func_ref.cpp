// src: MSVC STL <functional> std::_Func_impl_no_alloc<std::reference_wrapper<std::function<...>>>::_Do_call;
//      server.dll:0xa52020 (47 B), 0xa52100 (34 B).
#include "source2/nav_func_ref.h"

template class std::_Func_impl_no_alloc<
    std::reference_wrapper<std::function<NavSearchAreaResult_t(CNavArea&, NavSearchAreaInfo_t*)>>,
    NavSearchAreaResult_t, CNavArea&, NavSearchAreaInfo_t*>;

template class std::_Func_impl_no_alloc<
    std::reference_wrapper<std::function<NavSearchPosResult_t(const Vector&, const CNavArea&)>>,
    NavSearchPosResult_t, const Vector&, const CNavArea&>;
