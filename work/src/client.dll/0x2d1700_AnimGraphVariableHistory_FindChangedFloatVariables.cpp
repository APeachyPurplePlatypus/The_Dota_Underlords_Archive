// src: called by client.dll:0x2a84c0 (0x2a887c) with a variable history and two of its frames; the bit vector at +0x2e8
//      and the float array at +0x60 of a frame are those of client_anim_graph_networked_variables.h
#include "source2/client_anim_graph_networked_variables.h"

// client.dll:0x2d1700 (376 B)
void AnimGraphVariableHistory_t::FindChangedFloatVariables(const AnimGraphVariableFrame_t& from, const AnimGraphVariableFrame_t& to) {
    int nCount = from.m_FloatVariables.Count() < to.m_FloatVariables.Count() ? from.m_FloatVariables.Count() : to.m_FloatVariables.Count();
    m_FloatBits.Resize(nCount, false);
    for (int i = 0; i < nCount; ++i) {
        if (from.m_FloatVariables[i] != to.m_FloatVariables[i])
            m_FloatBits.Set(i);
    }
}
