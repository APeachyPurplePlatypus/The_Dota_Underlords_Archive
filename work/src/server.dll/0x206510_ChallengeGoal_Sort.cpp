// src: STL std::_Partition_by_median_guess_unchecked (server.dll:0x206510, 1,110 B, twin client.dll:0x6b6ad0)
//      and std::_Sort_unchecked (server.dll:0x201320, 574 B) called from challenge goal parser (server.dll:0x191090,
//      str "Failed to parse rewards for Challenge ID: %u config %u", "goal").
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

// src: guess - challenge reward tables parsed by server.dll:0x19cd30; destructor matched at server.dll:0x195c80
//      (work/src/client.dll/0x1c2de0_CVecDtor_1c2de0_dtor.cpp), move ctor at 0x206d60, move assign at 0x207030.
struct ChallengeRewards_t {
    CUtlVector<uint64_t> m_vecRewards00;  // +0x00
    uint32_t m_nFlags18;                  // +0x18
    CUtlVector<uint64_t> m_vecRewards20;  // +0x20
    CUtlVector<uint64_t> m_vecRewards38;  // +0x38
    CUtlVector<uint64_t> m_vecRewards50;  // +0x50
    CUtlVector<uint64_t> m_vecRewards68;  // +0x68
    CUtlVector<uint64_t> m_vecRewards80;  // +0x80
    CUtlVector<uint64_t> m_vecRewards98;  // +0x98
    CUtlVector<uint64_t> m_vecRewardsB0;  // +0xb0
};
static_assert(sizeof(ChallengeRewards_t) == 0xc8, "ChallengeRewards_t size");

// src: guess - one challenge goal threshold and its reward set (stride 0xd0 in server.dll:0x191090)
struct ChallengeGoal_t {
    uint32_t m_unRequiredProgress; // +0x00
    ChallengeRewards_t m_Rewards;  // +0x08
};
static_assert(sizeof(ChallengeGoal_t) == 0xd0, "ChallengeGoal_t size");

struct ChallengeGoalLess {
    bool operator()(const ChallengeGoal_t& lhs, const ChallengeGoal_t& rhs) const {
        return lhs.m_unRequiredProgress < rhs.m_unRequiredProgress;
    }
};

template void std::sort<ChallengeGoal_t*, ChallengeGoalLess>(
    ChallengeGoal_t*, ChallengeGoal_t*, ChallengeGoalLess);
