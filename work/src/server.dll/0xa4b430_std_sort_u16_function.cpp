// src: MSVC STL <algorithm> std::sort helper for unsigned short indices with a
//      std::function<bool(unsigned short, unsigned short)> predicate:
//   server.dll:0xa4b430 std::_Sort_unchecked<unsigned short*, std::_Ref_fn<std::function<bool(unsigned short, unsigned short)>>>
// The only user is server.dll:0xa3d410, which builds the std::function from a lambda
// (RTTI .?AV?$_Func_impl_no_alloc@V<lambda_3536213ac54fea2f4b8063c2f760e2fc>@@_NGG@std@@, vtable server.dll:0xfaad30)
// right before the sort call. That caller is not reconstructed yet, so std::sort is instantiated explicitly for
// its iterator and predicate types (the same device as work/src/client.dll/0x090620_std_string_ReallocateGrowBy.cpp);
// no caller is invented.
// Recipe: game (14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast).
#include <algorithm>
#include <functional>

template void std::sort<unsigned short*, std::function<bool(unsigned short, unsigned short)>>(
    unsigned short*, unsigned short*, std::function<bool(unsigned short, unsigned short)>);
