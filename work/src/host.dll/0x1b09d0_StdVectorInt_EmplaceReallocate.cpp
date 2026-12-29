// src: disasm host.dll:0x1b09d0 (431 B x3 across host.dll:0x1b09d0, server.dll:0x6d7290, client.dll:0x5b96f0)
//      std::vector<int>::_Emplace_reallocate<const int&> (MSVC 14.29 STL; called by server.dll:0x6d6519 protobuf diff)
//      neighbors: host.dll:0x1b0880 std::vector<int>::_Xlength, server.dll:0x6d7010 std::vector<int>::_Reallocate_exactly
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include <vector>

template int* std::vector<int>::_Emplace_reallocate<const int&>(int* const, const int&);
