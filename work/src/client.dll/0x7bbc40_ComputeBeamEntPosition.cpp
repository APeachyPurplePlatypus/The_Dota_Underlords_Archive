// src: public SDK game/shared/beam_shared.cpp ComputeBeamEntPosition; callers C_Beam::GetAbsStartPos (client.dll:0x7bd880) and GetAbsEndPos (0x7bd970).
// The shipped link expands C_BaseEntity::GetAttachment here, so its solved source is part of this one.
#include "0x7c6b50_C_BaseEntity_GetAttachmentOriginAngles.cpp"

// client.dll:0x7bbc40 (283 B). Never read: the third parameter, no caller sets it
bool ComputeBeamEntPosition(C_BaseEntity* pEnt, int nAttachment, bool bInterpretAttachmentIndexAsHitboxIndex, Vector& pt) {
    if (!pEnt)
        return false;

    {
        QAngle angles; // ends here: its place on the stack is used again for the centre below
        if (pEnt->GetAttachment(nAttachment, pt, angles))
            return true;
    }

    // Player origins are at their feet
    if (pEnt->IsPlayer())
        pt = pEnt->WorldSpaceCenterV();
    else
        pt = pEnt->m_pGameSceneNode->GetAbsOrigin();
    return true;
}
