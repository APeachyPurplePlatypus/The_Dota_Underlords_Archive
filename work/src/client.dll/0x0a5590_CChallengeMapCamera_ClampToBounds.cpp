// src: called at the end of client.dll:0xa3640 and 0xa4a40
#include "source2/client_dac_challenge_map_bevel.h"
#include "source2/client_dac_challenge_map_camera.h"

// client.dll:0xa5590
void CChallengeMapCamera::ClampToBounds(Vector* pvPosition) {
    if (GetBevelFraction(GetSqrDistanceToBox(m_Bounds.m_vMaxs, m_Bounds.m_vMins, *pvPosition)) > 1.0f) {
        Vector vClosest = GetClosestPoint(m_Bounds.m_vMaxs, m_Bounds.m_vMins, *pvPosition);
        *pvPosition = Normalized(*pvPosition - vClosest) * dac_map_square_bevel_size.GetFloat() + vClosest;
    }
}
