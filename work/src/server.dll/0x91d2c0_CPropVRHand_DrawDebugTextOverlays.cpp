// src: RTTI (.?AVCPropVRHand@@ in server.dll, vtable 0xf6e3c8 slot 84);
//      str "%d Hand Attachments:", "[%d] NULL", "(ACTIVE)", "(inactive)", " [default]", " [%d] (%d) %s (%s) %s%s".
// Reconstructed CPropVRHand::DrawDebugTextOverlays (server.dll:0x91d2c0, 841 B).
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_prop_vr_hand.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/entity_debug_game_system.h"
#include "source2/debug_overlay_game_system.h"
#include "source2/tier1/fmtstr.h"

// src: public Source 2 SDK CEntityInstance::entindex
inline int VRHand_EntIndex(const CEntityInstance* pEntity) {
    CEntityIndex nIndex = pEntity->GetEntityIndex();
    return nIndex.Get();
}

// server.dll:0x91d2c0 (841 B)
int32_t CPropVRHand::DrawDebugTextOverlays(uint64_t nOverlayBits, int32_t nFlags) {
    int32_t nOffset = Server_VRHandBaseDrawDebugTextOverlays(this, nOverlayBits, nFlags);
    DebugOverlay_EntityText(
        g_pCurrentDebugOverlay, this, nOffset++,
        CFmtStr("%d Hand Attachments:", m_hAttachments.Count()).Access(),
        0.0, 255, 255, 255, 255);
    for (int i = 0; i < m_hAttachments.Count(); i++) {
        CBaseVRHandAttachment* pAttachment = static_cast<CBaseVRHandAttachment*>(
            EntityInstanceFromHandle(g_pEntityList, m_hAttachments[i]));
        if (!pAttachment) {
            DebugOverlay_EntityText(
                g_pCurrentDebugOverlay, this, nOffset++,
                CFmtStr("[%d] NULL", i).Access(),
                0.0, 0, 255, 0, 255);
        } else {
            const char* pszActiveState = "";
            int r = 255;
            int g = 255;
            int b = 255;
            if (pAttachment->CanBeActive()) {
                CPropVRHand* pAttachedHand = static_cast<CPropVRHand*>(
                    EntitySystemInstance(EntitySystemHandle(pAttachment->m_hAttachedHand)));
                if (pAttachedHand && pAttachedHand->GetActiveHandAttachment() == pAttachment) {
                    pszActiveState = "(ACTIVE)";
                    r = 128;
                    g = 255;
                    b = 128;
                } else {
                    pszActiveState = "(inactive)";
                    r = 255;
                    g = 128;
                    b = 128;
                }
            }
            const char* pszDefault = "";
            if (pAttachment->IsDefaultAttachment()) {
                pszDefault = " [default]";
            }
            const char* pszClassname = pAttachment->m_pEntity->GetClassname();
            const char* pszDebugName = EntityIdentityGetDebugName(pAttachment->m_pEntity);
            DebugOverlay_EntityText(
                g_pCurrentDebugOverlay, this, nOffset++,
                CFmtStr(
                    " [%d] (%d) %s (%s) %s%s",
                    i,
                    VRHand_EntIndex(pAttachment),
                    pszDebugName,
                    pszClassname,
                    pszActiveState,
                    pszDefault).Access(),
                0.0, r, g, b, 255);
        }
    }
    return nOffset;
}
