#pragma once
// src: schema (work/schemas/client.dll.json: C_EnvVolumetricFogController 0x558, base C_BaseEntity 0x4d8);
//      verified against client.dll:0x288740 (4ch 179 B) & 0x288670 (3ch 194 B) via /GL + /LTCG.
// Standalone Source 2 client volumetric-fog input helper header
// (reads frozen client_env_volumetric_fog.h & client_entities.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero pad virtuals, zero disguised filler arrays).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_env_volumetric_fog.h"

extern void SetEntityNextClientThink(C_BaseEntity* pEnt, int32_t nThinkTick, const char* pszContext); // src: client.dll:0x7cdb40

class C_EnvVolumetricFogControllerOps : public C_EnvVolumetricFogController {
public:
    static constexpr uint32_t kEffectNoInterp = 0x04u;
    static constexpr uint32_t kEffectNoDraw = 0x20u;

    void InputEnable();  // client.dll:0x288740 (4ch, 179 B)
    void InputDisable(); // client.dll:0x288670 (3ch, 194 B)
};
static_assert(sizeof(C_EnvVolumetricFogControllerOps) == sizeof(C_EnvVolumetricFogController), "C_EnvVolumetricFogControllerOps size");
