// src: called by viewanim_addkeyframe (0x8a9bd6); RTTI .?AVCViewAngleKeyFrame@@ (vtable client.dll:0xe9c168);
//      public Source SDK 2013 game/client/c_viewangleanimation.cpp.
//   CViewAngleAnimation::AddKeyFrame (0x8aa1b0, 322 B).
#define SOURCE2_NO_GLOBAL_DELETE
#include "include/w206_view_angle_animation.h"

// client.dll:0x8aa1b0 (322 B)
void CViewAngleAnimation::AddKeyFrame(CViewAngleKeyFrame* pKeyFrame)
{
    pKeyFrame->m_vecAngles -= m_vecBaseAngles;
    m_KeyFrames.AddToTail(pKeyFrame);
}
