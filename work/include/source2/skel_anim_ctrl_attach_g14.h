#pragma once
// src: RTTI (.?AVCSkeletonAnimationController@@ in server.dll & client.dll);
//      str `"CSkeletonInstance::SetAnimationController can only be called once!\n"`;
//      imp:tier0.dll!AssertMsg_ConditionFailed;
//      disasm server.dll:0x6faea0 / client.dll:0x5f4260 (78 B x2, AttachSkeleton, exact-refs);
//      reads frozen source2/client_entities.h read-only.
// Canonical Source 2 CSkeletonAnimationController skeleton-attachment header (0 duplicated fields).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"

extern "C" __declspec(dllimport) bool AssertMsg_ConditionFailed(const void* pAssertLoc, const char* pMsg, ...);
extern const void* g_pSkelAnimAttachAssertLoc; // src: server.dll:0xef9f10, client.dll:0xe577a8

// Schema: CSkeletonAnimationController (sizeof == 16, m_pSkeletonInstance @ +0x08 in server.dll & client.dll)
class CSkeletonAnimationControllerBind {
public:
    virtual ~CSkeletonAnimationControllerBind();
    CSkeletonInstance* m_pSkeletonInstance; // +0x08

    void AttachSkeleton(CSkeletonInstance* pSkeleton); // src: server.dll:0x6faea0, client.dll:0x5f4260 (78 B x2)
};
static_assert(offsetof(CSkeletonAnimationControllerBind, m_pSkeletonInstance) == 0x08, "m_pSkeletonInstance offset");
static_assert(sizeof(CSkeletonAnimationControllerBind) == 16, "CSkeletonAnimationControllerBind size");
