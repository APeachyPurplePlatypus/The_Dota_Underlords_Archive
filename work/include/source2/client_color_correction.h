#pragma once
// src: RTTI .?AVC_ColorCorrection@@; schema (C_ColorCorrection sizeof 0x628, 19 fields); inline constructor in the schema
//      class ops client.dll:0x2ff710 (Source SDK c_colorcorrection.cpp constructor; the networked members are zeroed by
//      their own constructors first, the shipped code keeps those zero stores merged into 8-byte stores).
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_networkvar.h"

class C_ColorCorrection : public C_BaseEntity {
public:
    C_ColorCorrection() {
        m_MinFalloff = -1.0f;
        m_MaxFalloff = -1.0f;
        m_flFadeInDuration = 0.0f;
        m_flFadeOutDuration = 0.0f;
        m_flMaxWeight = 1.0f;
        m_flCurWeight = 0.0f;
        m_netlookupFilename[0] = '\0';
        m_bEnabled = false;
        m_bMaster = false;
        m_bClientSide = false;
        m_bExclusive = false;
        m_CCHandle = 0;
        m_bEnabledOnClient = false;
        m_flCurWeightOnClient = 0.0f;
        m_bFadingIn = false;
        m_flFadeStartWeight = 0.0f;
        m_flFadeStartTime = 0.0f;
        m_flFadeDuration = 0.0f;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void UpdateOnRemove() override;                        // slot 10, src: client.dll:0x7ef1b0
    void OnDataChanged(int32_t updateType);                // src: client.dll:0x7ef260 (public Source SDK name)

    Vector m_vecOrigin;                         // +0x04d8
    CNetworkVarBase<float> m_MinFalloff;        // +0x04e4
    CNetworkVarBase<float> m_MaxFalloff;        // +0x04e8
    CNetworkVarBase<float> m_flFadeInDuration;  // +0x04ec
    CNetworkVarBase<float> m_flFadeOutDuration; // +0x04f0
    CNetworkVarBase<float> m_flMaxWeight;       // +0x04f4
    CNetworkVarBase<float> m_flCurWeight;       // +0x04f8
    char m_netlookupFilename[260];              // +0x04fc
    CNetworkVarBase<bool> m_bEnabled;           // +0x0600
    CNetworkVarBase<bool> m_bMaster;            // +0x0601
    CNetworkVarBase<bool> m_bClientSide;        // +0x0602
    CNetworkVarBase<bool> m_bExclusive;         // +0x0603
    bool m_bEnabledOnClient;                    // +0x0604
    float m_flCurWeightOnClient;                // +0x0608
    bool m_bFadingIn;                           // +0x060c
    float m_flFadeStartWeight;                  // +0x0610
    float m_flFadeStartTime;                    // +0x0614
    float m_flFadeDuration;                     // +0x0618
    uint64_t m_CCHandle;                        // +0x0620
};
static_assert(offsetof(C_ColorCorrection, m_MinFalloff) == 0x4e4, "C_ColorCorrection::m_MinFalloff");
static_assert(offsetof(C_ColorCorrection, m_netlookupFilename) == 0x4fc, "C_ColorCorrection::m_netlookupFilename");
static_assert(offsetof(C_ColorCorrection, m_bEnabled) == 0x600, "C_ColorCorrection::m_bEnabled");
static_assert(offsetof(C_ColorCorrection, m_CCHandle) == 0x620, "C_ColorCorrection::m_CCHandle");
static_assert(sizeof(C_ColorCorrection) == 0x628, "C_ColorCorrection size");

extern CUtlVector<C_ColorCorrection*> g_ColorCorrections; // src: client.dll:0x115c208 (guess: name; atexit dtor client.dll:0xc7f3f0)
