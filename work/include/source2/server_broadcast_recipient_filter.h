#pragma once
// The filter that reaches every client, as sound functions build it in place.
// src: RTTI .?AVCReliableBroadcastRecipientFilter@@, .?AVCBroadcastRecipientFilter@@, .?AVCRecipientFilter@@; public Source SDK
//      recipientfilter.h. Do not include together with server_recipient_filter.h (its own CRecipientFilter, other destructor form).
#include "server_sound_patch.h" // IRecipientFilter
#include "tier1/kv3.h"

class CRecipientFilter : public IRecipientFilter {
public:
    CRecipientFilter();
    ~CRecipientFilter() override {}
    int GetNetworkBufType() const override;
    bool IsInitMessage() const override;
    int GetRecipientCount() const override;
    int* GetRecipientIndex(int* pResult, int slot) const override;

    void CopyFrom(const CRecipientFilter& src); // src: server.dll:0x766bd0
    void Reset();
    void AddPlayersOfTeam(int nTeam);    // src: server.dll:0x766f00
    void RemovePlayersOfTeam(int nTeam); // src: server.dll:0x766fe0

    int m_nNetworkBufType; // +0x08 guess: name, as in server_recipient_filter.h
    bool m_bInitMessage;   // +0x0c
    CUtlVectorKV3<int32_t, CUtlMemoryFixedGrowableKV3<int32_t, 33>> m_Recipients; // +0x10
    bool m_bUsingPredictionRules;  // +0xb0
    bool m_bIgnorePredictionCull;  // +0xb1

    void MakeReliable() { m_nNetworkBufType = 1; }
};
static_assert(sizeof(CRecipientFilter) == 0xb8, "CRecipientFilter size");

class CBroadcastRecipientFilter : public CRecipientFilter {
public:
    CBroadcastRecipientFilter(); // src: server.dll:0x3c7050
    ~CBroadcastRecipientFilter() override {}
};

class CReliableBroadcastRecipientFilter : public CBroadcastRecipientFilter {
public:
    CReliableBroadcastRecipientFilter() { m_nNetworkBufType = 1; }
    ~CReliableBroadcastRecipientFilter() override {}
};

// The clients that may hear a place. src: RTTI .?AVCPASFilter@@, .?AVCPASAttenuationFilter@@ (vtable server.dll:0xee18b8)
class CPASFilter : public CRecipientFilter {
public:
    explicit CPASFilter(const Vector& vecOrigin); // src: server.dll:0x4216c0
    ~CPASFilter() override {}
};

class CBaseEntity;

class CPASAttenuationFilter : public CPASFilter {
public:
    CPASAttenuationFilter(const Vector& vecOrigin, float flAttenuation) : CPASFilter(vecOrigin) { Filter(vecOrigin, flAttenuation); }
    // src: public Source SDK recipientfilter.h. Body in server_emit_sound.h, which has the complete CBaseEntity.
    CPASAttenuationFilter(CBaseEntity* entity, const char* lookupSound);
    ~CPASAttenuationFilter() override {}
    void Filter(const Vector& vecOrigin, float flAttenuation); // src: server.dll:0x767b20
};
