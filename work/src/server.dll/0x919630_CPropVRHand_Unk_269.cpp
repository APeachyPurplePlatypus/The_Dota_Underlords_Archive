// src: server.dll:0x919630, CPropVRHand primary vtable slot 269 (54 B).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_prop_vr_hand.h"

void CPropVRHand::CreateWeldJoint(matrix3x4_t transform)
{
    if (m_bInitialized)
        CPropVRTrackedObject::CreateWeldJoint(transform);
}
