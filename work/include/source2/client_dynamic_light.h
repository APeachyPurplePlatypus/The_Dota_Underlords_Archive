#pragma once
// src: RTTI .?AVC_DynamicLight@@; schema (C_DynamicLight sizeof 0x710, 7 fields); inline constructor in the schema class
//      ops client.dll:0x7f1c40; the two trailing pointers are the Source SDK members of C_DynamicLight (c_dynamiclight.cpp).
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

struct dlight_t;

void DynamicLight_BaseEntityOnDataChanged(C_BaseEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x7ca2b0

class C_DynamicLight : public C_BaseModelEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void UpdateOnRemove() override;                        // slot 10, client.dll:0x7f13b0 (311 B, 3 chunks)
    void OnDataChanged(int32_t nUpdateType);               // slot 86, client.dll:0x7f1260 (324 B, 5 chunks)

    uint8_t m_Flags = 0;       // +0x06e8
    uint8_t m_LightStyle = 0;  // +0x06e9
    float m_Radius = 0.0f;     // +0x06ec
    int32_t m_Exponent = 0;    // +0x06f0
    float m_InnerAngle = 0.0f; // +0x06f4
    float m_OuterAngle = 0.0f; // +0x06f8
    float m_SpotRadius = 0.0f; // +0x06fc
    dlight_t* m_pDynamicLight = nullptr; // +0x0700 (Source SDK name)
    dlight_t* m_pSpotlightEnd = nullptr; // +0x0708 (Source SDK name)
};
static_assert(offsetof(C_DynamicLight, m_Radius) == 0x6ec, "C_DynamicLight::m_Radius");
static_assert(offsetof(C_DynamicLight, m_SpotRadius) == 0x6fc, "C_DynamicLight::m_SpotRadius");
static_assert(sizeof(C_DynamicLight) == 0x710, "C_DynamicLight size");
