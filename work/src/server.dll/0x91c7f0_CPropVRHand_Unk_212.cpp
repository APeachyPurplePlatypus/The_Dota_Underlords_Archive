// src: server.dll:0x91c7f0, CPropVRHand primary vtable slot 212 (34 B).
// The shared CBaseModelEntity slot has no recovered name.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_prop_vr_hand.h"

void CPropVRHand::Unk_212()
{
    CPropVRTrackedObject::Unk_212();
    m_nAttachUseIndex = 0;
    m_nAttachHoldIndex = 0;
}
