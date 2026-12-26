// src: host.dll:0x1b08a0, server.dll:0x6d7130, client.dll:0x5b9540 (3-DLL shared std::allocator<uint32_t>::allocate)
// Reconstructed Source 2 Translation Unit: real MSVC 14.29 <memory> std::allocator<unsigned int>::allocate
// backed by frozen source2/tier0_memalloc.h global operator new (g_pMemAlloc->Alloc).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier0_memalloc.h"
#include <memory>

template unsigned int* std::allocator<unsigned int>::allocate(size_t);
