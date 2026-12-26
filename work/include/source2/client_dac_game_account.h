#pragma once
// src: RTTI .?AVCDACGameAccountClient@@, .?AV?$CProtoBufSharedObject@VCSOGameAccountClient@@$0GH@@GCSDK@@ (client.dll): the shared
//      object with the account data of the local player. The message is at +0x08 (mmr_level read at +0x24 by 0x1cda30).
#include "client_dac_party.h" // CProtoBufSharedObject
#include "gc_client_typecache.h"
#include "gcsdk_p19.h"

const int k_EGameAccountClient_SOTypeID = 0x67; // src: template argument in the RTTI name; guess: name
const uint32_t k_ESOIDTypeSteamID = 1;          // guess: name (owner type of the caches keyed by a Steam id)

class CDACGameAccountClient : public GCSDK::CProtoBufSharedObject<CSOGameAccountClient, k_EGameAccountClient_SOTypeID> {
public:
    // guess: name
    uint16_t GetMMRLevel() const { return static_cast<uint16_t>(m_nMMRLevelOverride >= 0 ? m_nMMRLevelOverride : static_cast<uint16_t>(Obj().mmr_level())); }
    uint16_t GetTurboMMRLevel() const { return static_cast<uint16_t>(m_nTurboMMRLevelOverride >= 0 ? m_nTurboMMRLevelOverride : static_cast<uint16_t>(Obj().turbo_mmr_level())); }

    int32_t m_nUnk70;            // +0x70 not read yet
    int32_t m_nMMRLevelOverride; // +0x74 guess: name; used instead of the message's level unless it is negative
    int32_t m_nUnk78;                 // +0x78 not read yet
    int32_t m_nUnk7C;                 // +0x7c not read yet
    int32_t m_nTurboMMRLevelOverride; // +0x80 guess: name; as m_nMMRLevelOverride (client.dll:0x1e20d7)
};
static_assert(offsetof(CDACGameAccountClient, m_nTurboMMRLevelOverride) == 0x80, "CDACGameAccountClient::m_nTurboMMRLevelOverride");
static_assert(sizeof(CDACGameAccountClient) == 0x88, "CDACGameAccountClient size");

extern GCSDK::CGCClientSOExt g_DACGCClient; // src: client.dll:0x11570e0; guess: name
extern uint64_t g_LocalSteamID64;           // src: client.dll:0x10c9e2b

// guess: name. The account object of the local player, or null.
inline const CDACGameAccountClient* GetLocalGameAccount() {
    GCSDK::CGCClientSharedObjectCache* pCache = g_DACGCClient.FindSOCache(GCSDK::CSOID(g_LocalSteamID64, k_ESOIDTypeSteamID));
    if (pCache) {
        GCSDK::CGCClientSharedObjectTypeCache* pTypeCache = pCache->FindTypeCache(k_EGameAccountClient_SOTypeID);
        if (pTypeCache && pTypeCache->GetCount() == 1)
            return static_cast<const CDACGameAccountClient*>(pTypeCache->GetObject(0));
    }
    return nullptr;
}
