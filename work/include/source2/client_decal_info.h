#pragma once
// src: CDecalInfo data description client.dll:0x843f10 (member names and offsets), size 0x98 client.dll:0x83ffe2;
//      RTTI .?AVPlaceDecalEvent_t@@ (vtable client.dll:0xd72398) on top of the generated CMsgPlaceDecalEvent.
// Needs the generated messages: /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src

#include <stddef.h>
#include <stdint.h>

#include "gameevents.pb.h"

class PlaceDecalEvent_t : public CMsgPlaceDecalEvent {};

class CDecalInfo {
public:
    ~CDecalInfo(); // src: client.dll:0x299ad0

    float m_flAnimationScale;      // +0x00
    float m_flAnimationLifeSpan;   // +0x04
    float m_flPlaceTime;           // +0x08
    float m_flFadeStartTime;       // +0x0c
    float m_flFadeDuration;        // +0x10
    int m_nVBSlot;                 // +0x14, -1 without one
    int m_nBoneIndex;              // +0x18
    void* m_hProjectedDecal;       // +0x20
    CDecalInfo* m_pNext;           // +0x28
    CDecalInfo* m_pPrev;           // +0x30
    PlaceDecalEvent_t m_decalEvent; // +0x38
    int m_nDecalMaterialIndex;     // +0x90
};
static_assert(offsetof(CDecalInfo, m_pNext) == 0x28, "CDecalInfo::m_pNext");
static_assert(offsetof(CDecalInfo, m_decalEvent) == 0x38, "CDecalInfo::m_decalEvent");
static_assert(sizeof(CDecalInfo) == 0x98, "CDecalInfo size");
