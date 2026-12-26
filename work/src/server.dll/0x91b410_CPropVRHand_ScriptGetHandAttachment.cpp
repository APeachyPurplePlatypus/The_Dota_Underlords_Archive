// src: str "ScriptGetHandAttachment" / "GetHandAttachment" ("Get the attachment on this hand",
//      registered by server.dll:0x91da3a at 0x91e041); schema CPropVRHand (m_hAttachments +0x900);
//      RTTI (.?AVCPropVRHand@@ : CPropVRTrackedObject, IVRHandSkeletonProxy); disasm (server.dll:0x91b410, 156 B, 4 chunks).

#include "include/entity_script_instance.h"
#include "include/w174_dac_entity_lookup.h"
#include "source2/server_prop_vr_tracked_object.h"
#include "source2/tier1/utlvector.h"
#include "source2/vscript/hscript.h"

class CPropVRHand : public CPropVRTrackedObject, public IVRHandSkeletonProxy {
public:
    HSCRIPT ScriptGetHandAttachment();

    void* m_pHandSkeletonState;                  // +0x870
    int32_t m_nHandSkeletonFlags;                // +0x878
    Vector m_vHandSkeletonOrigin;                // +0x87c
    QAngle m_qHandSkeletonAngles;                // +0x888
    int32_t m_nHandBoneCacheLo;                  // +0x894
    int32_t m_nHandBoneCacheHi;                  // +0x898
    Vector m_vHandSkeletonVelocity;              // +0x89c
    CBaseHandle m_hActiveHandAttachment;         // +0x8a8 (schema)
    CBaseHandle m_hHMDAvatar;                    // +0x8ac (schema)
    uint32_t m_bVrSkeletonActive;                // +0x8b0 (schema)
    int32_t m_nVrBoneCount;                      // +0x8b4 (schema)
    uint32_t m_unVrCompressedBoneTransformsSize; // +0x8b8 (schema)
    uint8_t m_vrCompressedBoneTransforms[68];    // +0x8bc (schema)
    CUtlVector<CBaseHandle> m_hAttachments;      // +0x900 (schema)
};
static_assert(offsetof(CPropVRHand, m_hActiveHandAttachment) == 0x8a8, "m_hActiveHandAttachment");
static_assert(offsetof(CPropVRHand, m_hAttachments) == 0x900, "m_hAttachments");

// src: str "ScriptGetHandAttachment" (server.dll:0x91b410, 156 B, 4 chunks)
HSCRIPT CPropVRHand::ScriptGetHandAttachment() {
    if (m_hAttachments.Count() != 0) {
        return reinterpret_cast<HSCRIPT>(CEntityInstance_GetScriptInstanceOrNull(EntityFromHandle(m_hAttachments[0])));
    }
    return nullptr;
}
