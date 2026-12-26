// src: disasm server.dll:0x6d7010 (277 B) std::vector<int>::_Reallocate_exactly
//      neighbors: server.dll:0x6d6f90 std::vector<int>::~vector, 0x6d6ff0 _Xlength, 0x6d71c0 allocator<int>::deallocate
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include <vector>

template void std::vector<int>::_Reallocate_exactly(size_t);
