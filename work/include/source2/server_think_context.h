#pragma once
// Setting a think function and its time with the context as the shipped code passes it: by the hash of the context name, 0 for the
// main think function. src: server.dll:0x3a5850 and 0x3a5ac0 (32-bit third / fourth argument).
// The hash is an object with a constructor, not a plain integer: its zero then shares a register with the other zeros of the
// function (server.dll:0x912960, 0x914250), which a null name or a literal 0 does not give.
// w139_think_context.h (work/src/server.dll/include) has the form that is built from a name.
#include "source2/server_entities.h"

// guess: name
struct ThinkContextHash_t {
    ThinkContextHash_t() : m_nHashCode(0) {}
    uint32_t m_nHashCode;
};

typedef void (CBaseEntity::*BASEPTR)(); // src: Source SDK (think function pointer type)

void EntitySetThink(CBaseEntity* pSelf, BASEPTR pfnThink, float flNextThink, ThinkContextHash_t context, void* pCtx); // src: server.dll:0x3a5850
void EntitySetThink(CBaseEntity* pSelf, void (*pfnThink)(), float flNextThink, ThinkContextHash_t context, void* pCtx); // src: server.dll:0x3a5850 (think functions this project declares without their class)
void EntitySetNextThink(CBaseEntity* pSelf, float flNextThink, ThinkContextHash_t context); // src: server.dll:0x3a5ac0
