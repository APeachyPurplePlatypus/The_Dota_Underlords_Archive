#pragma once
// src: RTTI (.?AVCBaseAnimatingCamera@@ in client.dll, vtable 0xe770b8, sizeof 0x88)
// Canonical Source 2 CBaseAnimatingCamera header.

#include <stddef.h>
#include <stdint.h>

#include "client_entity_handle_lookup.h"
#include "client_base_camera_ops.h"

// src: client.dll:0x770ca0 (CSkeletonInstance::GetAttachment(uint8_t, Vector&, QAngle&))
bool GetSkeletonAttachmentTransform(CSkeletonInstance* pSkeleton, uint8_t nAttachment, Vector* pOrigin, QAngle* pAngles);

class CBaseAnimatingCamera : public CBaseCamera {
public:
    explicit CBaseAnimatingCamera(ICameraManager* pManager)
        : CBaseCamera(pManager)
        , m_hEntity()
        , m_nAttachmentIndex(0) {}
    ~CBaseAnimatingCamera() override; // slot 0: client.dll:0x811680
    void Update() override;           // slot 3: client.dll:0x811770 (336 B)

    CEntityHandle m_hEntity;    // +0x80 guess: name
    int32_t m_nAttachmentIndex; // +0x84 guess: name
};
static_assert(offsetof(CBaseAnimatingCamera, m_hEntity) == 0x80, "CBaseAnimatingCamera::m_hEntity");
static_assert(offsetof(CBaseAnimatingCamera, m_nAttachmentIndex) == 0x84, "CBaseAnimatingCamera::m_nAttachmentIndex");
static_assert(sizeof(CBaseAnimatingCamera) == 0x88, "CBaseAnimatingCamera size");
