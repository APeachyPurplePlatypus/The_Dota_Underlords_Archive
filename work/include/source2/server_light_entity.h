#pragma once
// src: RTTI (.?AVCLightEntity@@ in server.dll); schema (work/schemas/server.dll.json: CLightEntity 0x640, base CBaseModelEntity 0x638);
//      str "light_omni" / "CLightEntity" / "An omnidirectional light entity" (server.dll:0x3ce430);
//      str "SetLightEnabled", "TurnOn", "TurnOff", "Toggle", "SetLightColor", "SetLightBrightness",
//          "SetAppearance", "SetCustomAppearance" (entity class getter server.dll:0x3ce580).
// Source 2 server CLightEntity header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "variant.h"

class CEntityInstance;
class CLightComponent;

class CLightEntity : public CBaseModelEntity {
public:
    // src: server.dll:0x3cef40 ("SetLightEnabled") bound in server.dll:0x3ce580 through 4-arg invoker 0x3c67e0.
    // guess: method names (Input + input table name).
    void InputSetLightEnabled(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value);
    // src: server.dll:0x3cf0c0, 0x3cf120, 0x3cf180, 0x3cf1f0, 0x3cf2e0, 0x3cf360, 0x3cf4e0 bound in server.dll:0x3ce580
    // through inputdata_t invoker 0x3c67a0.
    void InputTurnOn(inputdata_t& inputdata);
    void InputTurnOff(inputdata_t& inputdata);
    void InputToggle(inputdata_t& inputdata);
    void InputSetLightColor(inputdata_t& inputdata);
    void InputSetLightBrightness(inputdata_t& inputdata);
    void InputSetAppearance(inputdata_t& inputdata);
    void InputSetCustomAppearance(inputdata_t& inputdata);
    void UpdateOnRemove() override; // slot 10, server.dll:0x3cebc0 (shared by every light class)
    void ComputeWorldSpaceSurroundingBox(Vector* pWorldMins, Vector* pWorldMaxs) override; // slot 66, server.dll:0x3ced70

    CLightComponent* m_CLightComponent; // src: schema +0x638
};
static_assert(offsetof(CLightEntity, m_CLightComponent) == 0x638, "CLightEntity::m_CLightComponent");
static_assert(sizeof(CLightEntity) == 0x640, "CLightEntity size");
