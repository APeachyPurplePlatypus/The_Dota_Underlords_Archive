#pragma once
// src: RTTI (.?AVCInfoDynamicShadowHint@@, .?AVCLogicRelay@@ in client.dll)
//      schema (work/schemas/client.dll.json: CInfoDynamicShadowHint +0x4d8..+0x4f0,
//              CLogicRelay +0x4d8..+0x530)
//      disasm client.dll:0x2516f0, 0x736cd0
// Canonical Source 2 client shadow hint and logic relay methods
// (reads client_entities.h & client_props.h 100% read-only; 0 shadow structs, 0 pad virtuals, 0 ODR).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_props.h"

struct CEntityIOVariant {
    union {
        uint64_t m_nRaw;
        void* m_pHeapBuf;
    };
    union {
        uint32_t m_nTypeAndFlags; // +0x08
        struct {
            uint16_t m_nFieldType; // +0x08
            uint16_t m_nFlags;     // +0x0a (bit 0 = heap buffer)
        };
    };

    CEntityIOVariant() {
        m_nTypeAndFlags = 0;
        m_nRaw = 0;
    }
    ~CEntityIOVariant() {
        if (m_nFlags & 1u) {
            g_pMemAlloc->Free(m_pHeapBuf);
        }
    }
};
static_assert(sizeof(CEntityIOVariant) == 0x10, "CEntityIOVariant size");

extern void EntityIO_FireOutput(
    CEntityIOOutputData* pOutput,
    C_BaseEntity* pActivator,
    C_BaseEntity* pCaller,
    const CEntityIOVariant* pValue,
    float flDelay);                                  // src: client.dll:0xa6b510
extern void LogicRelay_RemoveEntity(C_BaseEntity* pEnt); // src: client.dll:0x706210

// src: schema (work/schemas/client.dll.json CInfoDynamicShadowHint, sizeof 0x4f0, 5 fields)
class CInfoDynamicShadowHintClientOps : public C_BaseEntity {
public:
    bool m_bDisabled;        // +0x4d8
    float m_flRange;         // +0x4dc
    int32_t m_nImportance;   // +0x4e0
    int32_t m_nLightChoice;  // +0x4e4
    CBaseHandle m_hLight;    // +0x4e8
    uint32_t m_nTailAlign;   // +0x4ec

    bool IsPointInShadowRange(const Vector& vecPoint); // src: client.dll:0x2516f0 (128 B)
};
static_assert(offsetof(CInfoDynamicShadowHintClientOps, m_flRange) == 0x4dc, "CInfoDynamicShadowHintClientOps::m_flRange");
static_assert(sizeof(CInfoDynamicShadowHintClientOps) == 0x4f0, "CInfoDynamicShadowHintClientOps size");

// src: schema (work/schemas/client.dll.json CLogicRelay, sizeof 0x530, 7 fields)
class CLogicRelayClientOps : public C_BaseEntity {
public:
    CEntityIOOutputData m_OnTrigger; // +0x4d8
    CEntityIOOutputData m_OnSpawn;   // +0x500
    bool m_bDisabled;                // +0x528
    bool m_bWaitForRefire;           // +0x529
    bool m_bTriggerOnce;             // +0x52a
    bool m_bFastRetrigger;           // +0x52b
    bool m_bPassthoughCaller;        // +0x52c
    uint8_t m_nTailAlign[3];         // +0x52d..+0x530

    void FireOnSpawnRelay(); // src: client.dll:0x736cd0 (108 B)
};
static_assert(offsetof(CLogicRelayClientOps, m_OnSpawn) == 0x500, "CLogicRelayClientOps::m_OnSpawn");
static_assert(offsetof(CLogicRelayClientOps, m_bTriggerOnce) == 0x52a, "CLogicRelayClientOps::m_bTriggerOnce");
static_assert(sizeof(CLogicRelayClientOps) == 0x530, "CLogicRelayClientOps size");
