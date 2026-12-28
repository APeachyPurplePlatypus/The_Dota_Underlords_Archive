#pragma once
// src: RTTI (.?AVCDACShadowBoundarySystem@@ in client.dll:0x761460, COL 0xf3e860, vtable 0xe58160),
//      str ("r_dac_shadow_focus_area_square_size" in client.dll:0x03d6e0),
//      disasm client.dll:0x761490 (282 B, 3 chunks), PostSpawnGroupLoad 0x761090, PostSpawnGroupUnload 0x761410.
// Canonical Source 2 CDACShadowBoundarySystem header (inherits CAutoGameSystem, sizeof == 0x30).

#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/mathlib/vector.h"
#include "source2/mathlib/vector4d.h"
#include "source2/scene_object.h"
#include "source2/tier1/convar.h"

class CDACShadowBoundarySystem : public CAutoGameSystem {
public:
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;     // slot 15: client.dll:0x761090
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override; // slot 17: client.dll:0x761410
    void SetGameSystemGlobal(IGameSystem* pSystem) override;                    // slot 35: client.dll:0x761070
    ~CDACShadowBoundarySystem() override;                                       // slot 38: client.dll:0x761460 (operator delete 0x30)

    uint32_t m_nBoundaryState; // +0x10 guess: unreferenced 4-byte member before m_vMins (zero in static instance client.dll:0x10b3880)
    Vector m_vMins;            // +0x14 (client.dll:0x10b3884)
    Vector m_vMaxs;            // +0x20 (client.dll:0x10b3890)
};
static_assert(offsetof(CDACShadowBoundarySystem, m_vMins) == 0x14, "CDACShadowBoundarySystem::m_vMins offset");
static_assert(offsetof(CDACShadowBoundarySystem, m_vMaxs) == 0x20, "CDACShadowBoundarySystem::m_vMaxs offset");
static_assert(sizeof(CDACShadowBoundarySystem) == 0x30, "CDACShadowBoundarySystem size");

extern CDACShadowBoundarySystem g_DACShadowBoundarySystem; // src: client.dll:0x10b3870
extern ConVar r_dac_shadow_focus_area_square_size;         // src: str "r_dac_shadow_focus_area_square_size" client.dll:0x1162540

// Applies shadow focus area min/max bounds to a scene view's Vector4D attribute map (guess: name).
void SetDACShadowBoundaryAttributes(CVector4DAttributeMap* pAttrMap, bool bDisable, int nMode); // src: client.dll:0x761490
