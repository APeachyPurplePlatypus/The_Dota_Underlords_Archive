#pragma once
// src: RTTI (.?AVCFootstepLandedTagListener@@, .?AVIAnimTagListener@@);
//      server.dll:0x6f0ae0 / client.dll:0x5e3f60 (scalar deleting dtor, 92 B, exact-refs, zero /d2).

#include "anim_tag_listener.h"

class CFootstepLandedTagListener : public IAnimTagListener {
public:
    void* m_pOwner;          // +0x08
    AnimTagRefPtr m_pSound; // +0x10
    CFootstepLandedTagListener();
    explicit CFootstepLandedTagListener(void* pOwner) : m_pOwner(pOwner) { m_pSound.m_pObj = nullptr; }
    virtual ~CFootstepLandedTagListener() override = default;
    void OnAnimTag(IAnimTag* pTag, void* pArg) override;
};
static_assert(offsetof(CFootstepLandedTagListener, m_pOwner) == 0x08, "CFootstepLandedTagListener::m_pOwner");
static_assert(offsetof(CFootstepLandedTagListener, m_pSound) == 0x10, "CFootstepLandedTagListener::m_pSound");
static_assert(sizeof(CFootstepLandedTagListener) == 0x18, "CFootstepLandedTagListener size");
