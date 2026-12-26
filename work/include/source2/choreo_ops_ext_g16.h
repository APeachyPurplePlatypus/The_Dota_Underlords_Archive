#pragma once
// src: disasm server.dll / client.dll choreography event & channel operations (4 pairs = 8 rows):
//      0xb050f0/0xa397d0 (62 B, exact-refs), 0xb039e0/0xa388a0 (94 B),
//      0xb03c20/0xa38a30 (138 B, exact-refs), 0xb068d0/0xa3af40 (114 B);
//      reuses frozen choreo_event_ops_g15.h read-only.
// Canonical Source 2 choreography extended event/channel operations header.

#include <stddef.h>
#include <stdint.h>

#include "source2/choreo_event_ops_g15.h"

struct ChoreoTagTypeEntry_t {
    int32_t m_nType;       // +0x00
    uint32_t m_nReserved;  // +0x04
    const char* m_pszName; // +0x08
};
static_assert(sizeof(ChoreoTagTypeEntry_t) == 0x10, "ChoreoTagTypeEntry_t size");

extern ChoreoTagTypeEntry_t g_ChoreoTagTypeTable[3]; // src: server.dll:0x1116420, client.dll:0x106a320

int32_t ChoreoTagTypeNameToEnum(const char* pszName);

class CChoreoEventRampExt : public CChoreoEventRamp {
public:
    void SetAbsoluteTime(float flTime);
};
static_assert(sizeof(CChoreoEventRampExt) == sizeof(CChoreoEventRamp), "CChoreoEventRampExt size");

class CChoreoEventControllerExt : public CChoreoEventController {
public:
    ChoreoEventTag_t* FindTag(const char* pszName);
};
static_assert(sizeof(CChoreoEventControllerExt) == sizeof(CChoreoEventController), "CChoreoEventControllerExt size");

int32_t ChoreoEvent_GetUniqueID(const void* pEvent); // src: server.dll:0xb04080

class CChoreoChannelEvents {
public:
    virtual ~CChoreoChannelEvents();
    void* FindEventByID(int32_t nEventID) const;

    CUtlVectorRaw m_Events; // +0x08..+0x20
};
static_assert(offsetof(CChoreoChannelEvents, m_Events) == 0x08, "CChoreoChannelEvents::m_Events offset");
