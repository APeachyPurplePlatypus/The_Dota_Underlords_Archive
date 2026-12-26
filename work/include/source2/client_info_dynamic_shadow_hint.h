#pragma once
// src: RTTI .?AVCInfoDynamicShadowHint@@, .?AVCInfoDynamicShadowHintBox@@ (client.dll; the client classes carry
//      the same names as the server ones: never include this header next to server_entities.h);
//      schema (client.dll.json: CInfoDynamicShadowHint sizeof 0x4f0, 5 fields, base C_PointEntity;
//      CInfoDynamicShadowHintBox sizeof 0x508, m_vBoxMins +0x4f0, m_vBoxMaxs +0x4fc);
//      schema class ops client.dll:0x3134a0 / 0x313690 (inline constructors).
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_point_entity.h"

class ISchemaSystemTypeScope;

class CInfoDynamicShadowHint : public C_PointEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)

    bool m_bDisabled = false;           // +0x04d8
    float m_flRange = 0.0f;             // +0x04dc
    int32_t m_nImportance = 0;          // +0x04e0
    int32_t m_nLightChoice = 0;         // +0x04e4
    CHandle<C_BaseEntity> m_hLight;     // +0x04e8 (constructed invalid)
};
static_assert(offsetof(CInfoDynamicShadowHint, m_bDisabled) == 0x4d8, "CInfoDynamicShadowHint::m_bDisabled");
static_assert(offsetof(CInfoDynamicShadowHint, m_hLight) == 0x4e8, "CInfoDynamicShadowHint::m_hLight");
static_assert(sizeof(CInfoDynamicShadowHint) == 0x4f0, "CInfoDynamicShadowHint size");

class CInfoDynamicShadowHintBox : public CInfoDynamicShadowHint {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    Vector m_vBoxMins; // +0x04f0
    Vector m_vBoxMaxs; // +0x04fc
};
static_assert(offsetof(CInfoDynamicShadowHintBox, m_vBoxMins) == 0x4f0, "CInfoDynamicShadowHintBox::m_vBoxMins");
static_assert(sizeof(CInfoDynamicShadowHintBox) == 0x508, "CInfoDynamicShadowHintBox size");
