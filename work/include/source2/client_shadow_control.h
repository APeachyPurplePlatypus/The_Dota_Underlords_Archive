#pragma once
// src: RTTI .?AVC_ShadowControl@@; schema (C_ShadowControl sizeof 0x4f0, 5 fields); inline constructor in the schema class
//      ops client.dll:0x807ad0.
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_networkvar.h"

class C_ShadowControl : public C_BaseEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CNetworkVectorBase<Vector> m_shadowDirection;      // +0x04d8
    CNetworkColor32 m_shadowColor;                     // +0x04e4
    CNetworkVarBase<float> m_flShadowMaxDist;          // +0x04e8
    CNetworkVarBase<bool> m_bDisableShadows;           // +0x04ec
    CNetworkVarBase<bool> m_bEnableLocalLightShadows;  // +0x04ed
};
static_assert(offsetof(C_ShadowControl, m_shadowColor) == 0x4e4, "C_ShadowControl::m_shadowColor");
static_assert(offsetof(C_ShadowControl, m_bDisableShadows) == 0x4ec, "C_ShadowControl::m_bDisableShadows");
static_assert(sizeof(C_ShadowControl) == 0x4f0, "C_ShadowControl size");
