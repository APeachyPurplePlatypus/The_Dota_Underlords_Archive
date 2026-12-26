// src: public Source SDK game/server/recipientfilter.cpp
#include "source2/server_recipient_filter.h"

// server.dll:0x766bd0
void CRecipientFilter::CopyFrom(const CRecipientFilter& src) {
    m_nNetworkBufType = src.GetNetworkBufType();
    m_bInitMessage = src.IsInitMessage();
    m_bUsingPredictionRules = src.IsUsingPredictionRules();
    m_bIgnorePredictionCull = src.IgnorePredictionCull();
    int c = src.GetRecipientCount();
    for (int i = 0; i < c; ++i)
        m_Recipients.AddToTail(src.GetRecipientIndex(i));
}
