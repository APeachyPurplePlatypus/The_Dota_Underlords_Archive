#pragma once
// src: RTTI (.?AVCPushBlockerEnum@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x8b46f0);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPushBlockerEnum header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "server_trace_filter_against_entity_list.h"

class CPushBlockerEnum;

extern int32_t g_nPushBlockerEnumCount; // src: server.dll:0x12b8628

CBaseEntity* Server_PushBlockerGetCandidate(CPushBlockerEnum* pEnum, void* pHandle); // src: server.dll:0x8b4730
void Server_PushBlockerAddEntity(void* pPusher, CBaseEntity* pEntity);               // src: server.dll:0x8b32b0

// ---- CPushBlockerEnum (server.dll physics push enumerator) ----
class CPushBlockerEnum : public CTraceFilter {
public:
    CPushBlockerEnum();
    // slot 0: the implicit destructor, scalar deleting form server.dll:0x8b49e0 (173 B)

    bool EnumElement(void* pHandle); // server.dll:0x8b46f0 (57 B)

    void* m_pPusher;                          // +0x30
    CBaseEntity* m_pRootHighestParent;        // +0x38 public SDK name (the candidate's root parent is compared with it, server.dll:0x8b489c)
    CTraceFilterAgainstEntityList m_pushedFilter; // +0x40 guess: name
    int32_t m_nCollisionAttributes[8];        // +0x88 guess: name (walked as 32-bit values, server.dll:0x8b4804)
    int32_t m_nCollisionAttributeCount;       // +0xa8 guess: name
};
static_assert(offsetof(CPushBlockerEnum, m_pPusher) == 0x30, "CPushBlockerEnum::m_pPusher");
static_assert(offsetof(CPushBlockerEnum, m_pushedFilter) == 0x40, "CPushBlockerEnum::m_pushedFilter");
static_assert(sizeof(CPushBlockerEnum) == 0xb0, "CPushBlockerEnum size");
