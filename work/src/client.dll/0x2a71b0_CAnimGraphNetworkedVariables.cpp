// src: RTTI .?AVCAnimGraphNetworkedVariables@@ (vtable client.dll:0xd79ec8); schema field names (client.dll.json).
// Constructor, history ring constructor / destructor, history reset and the interpolating accessors.
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/client_anim_graph_networked_variables.h"

CAnimGraphNetworkedVariables::CAnimGraphNetworkedVariables()
    : m_InterpolationHook(this),
      m_nLastStoredFrame(0),
      m_nLatestFrame(0),
      m_flInterpolatedFrame(0.0),
      m_bUsePredictedValues(false),
      m_flLastTeleportTime(0.0f),
      m_bHistoryFlags() {
}

AnimGraphVariableHistory_t::AnimGraphVariableHistory_t() {
}

AnimGraphVariableHistory_t::~AnimGraphVariableHistory_t() {
}

float CAnimGraphNetworkedVariables::GetFloatVariable(int nSet, int nIndex, bool bInterpolate, bool bLatestFrame) const {
    if (m_bUsePredictedValues) {
        if (nSet == ANIMGRAPH_VARIABLES_PRED_NET)
            return m_PredNetFloatVariables[nIndex];
        if (nSet == ANIMGRAPH_VARIABLES_LOCAL_PRED)
            return m_LocalPredFloatVariables[nIndex];
    }
    const AnimGraphVariableHistory_t& history = m_History[nSet];
    if (bInterpolate) {
        unsigned int nFrame = (unsigned int)m_flInterpolatedFrame;
        float flFrom = history.Frame(nFrame).m_FloatVariables[nIndex];
        float flTo = history.Frame(nFrame + 1).m_FloatVariables[nIndex];
        return flFrom + (flTo - flFrom) * (m_flInterpolatedFrame - nFrame);
    }
    unsigned int nFrame = bLatestFrame ? m_nLatestFrame : (unsigned int)m_flInterpolatedFrame;
    return history.Frame(nFrame).m_FloatVariables[nIndex];
}

Vector CAnimGraphNetworkedVariables::GetVectorVariable(int nSet, int nIndex, bool bInterpolate, bool bLatestFrame) const {
    if (m_bUsePredictedValues) {
        if (nSet == ANIMGRAPH_VARIABLES_PRED_NET)
            return m_PredNetVectorVariables[nIndex];
        if (nSet == ANIMGRAPH_VARIABLES_LOCAL_PRED)
            return m_LocalPredVectorVariables[nIndex];
    }
    const AnimGraphVariableHistory_t& history = m_History[nSet];
    if (bInterpolate) {
        unsigned int nFrame = (unsigned int)m_flInterpolatedFrame;
        Vector vecFrom = history.Frame(nFrame).m_VectorVariables[nIndex];
        Vector vecTo = history.Frame(nFrame + 1).m_VectorVariables[nIndex];
        float flFraction = (float)(m_flInterpolatedFrame - nFrame);
        return Vector(vecFrom.x + (vecTo.x - vecFrom.x) * flFraction, vecFrom.y + (vecTo.y - vecFrom.y) * flFraction,
                      vecFrom.z + (vecTo.z - vecFrom.z) * flFraction);
    }
    unsigned int nFrame = bLatestFrame ? m_nLatestFrame : (unsigned int)m_flInterpolatedFrame;
    return history.Frame(nFrame).m_VectorVariables[nIndex];
}

void CAnimGraphNetworkedVariables::ResetHistory() {
    m_bHistoryFlags[1] = true;
    m_flInterpolatedFrame = 0.0;
    m_nLatestFrame = 0;
    m_nLastStoredFrame = -1;
    for (int nSet = 0; nSet < ANIMGRAPH_VARIABLES_SET_COUNT; nSet++) {
        for (int nSlot = 0; nSlot < AnimGraphVariableHistory_t::FRAME_COUNT; nSlot++)
            StoreHistoryFrame(nSet, nSlot, nSlot);
    }
}
