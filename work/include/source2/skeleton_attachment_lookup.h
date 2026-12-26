#pragma once
// CSkeletonInstance::LookupAttachment as the shipped code expands it: the token of the name, then the override object, then the model.
// src: client.dll:0x770a90 (by name); the recorded client.dll:0x771390, 0x8e1a60 (by token)
// Matched with it: server.dll:0x6f43c0, 0x722580, 0x7c92d0, 0x91c100, 0x91c200, 0x91c300, 0x91c6b0, 0x91cde0
#include "client_entities.h"
#include "interfaces/istringtokensystem.h"

class CStudioHdr;
uint8_t Studio_LookupAttachment(const CStudioHdr* pStudioHdr, CUtlStringToken nName); // src: server.dll:0xb9d880, client.dll:0xaec5c0; the attachment number, 0 without one. guess: name

// guess: name. The override object of the entity answers first, then the model.
inline uint8_t LookupAttachment(const CSkeletonInstance* pSkeleton, CUtlStringToken nName) {
    uint8_t nAttachment;
    if (pSkeleton->m_pAttachmentOverride && pSkeleton->m_pAttachmentOverride->LookupAttachmentOverride(nName, &nAttachment) == 0)
        return nAttachment;
    CStudioHdr** hModel = static_cast<CStudioHdr**>(pSkeleton->m_modelState.m_hModel);
    if (!hModel)
        return 0;
    return Studio_LookupAttachment(*hModel, nName);
}

inline uint8_t CSkeletonInstance::LookupAttachment(const char* pszName) {
    CStudioHdr** hModel = static_cast<CStudioHdr**>(m_modelState.m_hModel);
    if (!hModel || !*hModel)
        return 0;
    return ::LookupAttachment(this, StringTokenOrZero(pszName));
}
