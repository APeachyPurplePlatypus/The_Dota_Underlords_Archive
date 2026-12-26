// The function object that collects the entity indices of the client units.
// src: RTTI .?AV?$_Func_impl_no_alloc@V<lambda_63fd99f60c48bf7f2159fa02b825dc9f>@@XHPEAVC_DAC_NPC@@@std@@, created in
//      client.dll:0x681430. The original is a lambda; guess: its name here
#include "source2/tier0_memalloc.h"

#include <functional>
#include <set>

class C_DAC_NPC;

struct CollectUnitEntIndices {
    // The unit itself is not used.
    void operator()(int nEntIndex, C_DAC_NPC*) const { m_setEntIndices.insert(nEntIndex); }

    std::set<int>& m_setEntIndices;
};

// client.dll:0x6b1a90 (202 B): _Do_call
template class std::_Func_impl_no_alloc<CollectUnitEntIndices, void, int, C_DAC_NPC*>;
