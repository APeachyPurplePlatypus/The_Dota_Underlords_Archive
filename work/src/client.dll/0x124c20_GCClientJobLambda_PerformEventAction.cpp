// src: RTTI (.?AV?$GCClientJobLambda@...@GCSDK@@ in client.dll)
//      client.dll:0x124c20 (54 B) - GCClientJobLambda::BYieldingRunJob forwarding to client.dll:0x111300

#include <stdint.h>
#include "source2/gcsdk_job_lambda.h"

extern void BYieldingPerformEventAction(
    uint16_t unEventID,
    bool bClaimAll,
    uint32_t unActionID,
    uint32_t unScore,
    uint32_t unExtra); // src: client.dll:0x111300; guess: name

// src: guess - lambda closure for GCClientJobLambda at client.dll:0x124c20
struct PerformEventActionClosure {
    uint16_t m_unEventID;
    bool m_bClaimAll;
    uint32_t m_unActionID;
    uint32_t m_unScore;
    uint32_t m_unExtra;

    void operator()() const {
        BYieldingPerformEventAction(m_unEventID, m_bClaimAll, m_unActionID, m_unScore, m_unExtra);
    }
};

template class GCSDK::GCClientJobLambda<PerformEventActionClosure>;
