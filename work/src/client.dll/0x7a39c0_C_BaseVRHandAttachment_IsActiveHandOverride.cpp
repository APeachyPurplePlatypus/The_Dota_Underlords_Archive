// src: RTTI (.?AVC_BaseVRHandAttachment@@ / .?AVC_VRHandModelOverride@@ slot 265 / +0x848 in client.dll:0x7a39c0, 144 B);
//      reads client_vr_hand_model_override.h and client_entity_handle_lookup.h read-only.
#include "source2/client_vr_hand_model_override.h"
#include "source2/client_entity_handle_lookup.h"

// client.dll:0x7a39c0 (144 B)
bool C_BaseVRHandAttachment::IsActiveHandOverride() const {
    C_BaseEntity* pHand = ClientSystemEntityFromHandle(m_hAttachedHand);
    if (!pHand) {
        return false;
    }
    return static_cast<IVrAttachHandEntity*>(pHand)->GetActiveAttachment() == this;
}
