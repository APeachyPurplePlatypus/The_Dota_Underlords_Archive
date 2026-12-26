// CBaseCombatWeapon::GetTracerAttachment: the attachment of the muzzle, looked up once.
// src: RTTI CBaseCombatWeapon slot 139; str "muzzle"; schema m_nTracerAttachmentIndex
#include "source2/server_entities.h"
#include "source2/skeleton_attachment_lookup.h"

#define TRACER_ATTACHMENT_UNKNOWN -2 // guess: name; the value before the first lookup

// server.dll:0x7c92d0 (225 B)
int CBaseCombatWeapon::GetTracerAttachment() {
    if (m_nTracerAttachmentIndex == TRACER_ATTACHMENT_UNKNOWN)
        m_nTracerAttachmentIndex = m_pGameSceneNode->GetSkeletonInstance()->LookupAttachment("muzzle");
    return m_nTracerAttachmentIndex;
}
