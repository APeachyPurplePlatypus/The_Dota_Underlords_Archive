// src: public Source SDK responserules/runtime/response_types.cpp CRR_Response::GetRespeakDelay (flag RG_RESPEAKDELAY)
#include "source2/response_types.h"

extern float RandomInterval(const interval_t& interval); // src: client.dll:0xc23690

// client.dll:0xbf47b0
float CRR_Response::GetRespeakDelay() const {
    if (m_Params.flags & ResponseParams::RG_RESPEAKDELAY) {
        interval_t temp;
        m_Params.respeakdelay.ToInterval(temp);
        return RandomInterval(temp);
    }
    return 0.0f;
}
