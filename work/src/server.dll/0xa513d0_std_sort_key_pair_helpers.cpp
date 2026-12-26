// src: MSVC STL <algorithm> std::sort helpers for an array of 8-byte key pairs sorted with a function-pointer
//      predicate:
//   server.dll:0xa513d0 std::_Partition_by_median_guess_unchecked<SortKeyPair_t*, bool (*)(const SortKeyPair_t&, const SortKeyPair_t&)>
//   server.dll:0xa53d10 std::_Guess_median_unchecked (same template arguments)
// Reached from std::_Sort_unchecked server.dll:0xa4b0d0, whose two users are server.dll:0xa28250 (call at
// 0xa291e1: array = [obj+0x38], count = [obj+0x30], predicate server.dll:0x9e5a20) and server.dll:0xa2ca49 (call
// at 0xa2d2b0, predicate server.dll:0x09a850). Neither caller is reconstructed yet, so std::sort is instantiated
// explicitly for the iterator and predicate types (the same device as
// work/src/client.dll/0x090620_std_string_ReallocateGrowBy.cpp); no caller is invented.
// Recipe: game (14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast).
#include <algorithm>
#include <stdint.h>

// guess: type and member names. Layout from the predicate server.dll:0x9e5a20: +0 compared unsigned (ascending),
//        then +4 compared signed (ascending); elements are 8 bytes (callers step the array by 8).
struct SortKeyPair_t {
    uint32_t m_nKey;
    int32_t m_nIndex;
};

typedef bool (*SortKeyPairLess_t)(const SortKeyPair_t&, const SortKeyPair_t&);

template void std::sort<SortKeyPair_t*, SortKeyPairLess_t>(SortKeyPair_t*, SortKeyPair_t*, SortKeyPairLess_t);
