#pragma once
#include "source2/client_entities.h"
#include "source2/handposepair.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/tier1/kv3.h"

extern void CEntityInstance_Spawn(CEntityInstance*, const CEntityKeyValues*); // src: client.dll:0xa69540
extern uint32_t GetModelFlags(const CStudioHdr*); // src: client.dll:0xaef220
extern KeyValues3* FindModelKeyValues(const CStudioHdr*, const char*); // src: client.dll:0xaebfb0
extern void AngleMatrix(const QAngle&, const Vector&, matrix3x4_t&); // src: client.dll:0xad5770
extern CUtlSymbolLarge AllocPooledString(const char*); // src: client.dll:0xa57610
extern const Vector g_defaultHandOrigin; // src: client.dll:0x111c8b0
extern const QAngle g_defaultHandAngles; // src: client.dll:0x111c868
