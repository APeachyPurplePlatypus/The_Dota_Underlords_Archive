// CBaseAnimating::LookupAttachment: the number of an attachment by name, 0 without one.
// src: public Source SDK baseanimating.h (name)
#include "source2/server_entities.h"
#include "source2/skeleton_attachment_lookup.h"

// server.dll:0x6f43c0 (242 B)
int CBaseAnimating::LookupAttachment(const char* pszAttachmentName) {
    return m_pGameSceneNode->GetSkeletonInstance()->LookupAttachment(pszAttachmentName);
}
