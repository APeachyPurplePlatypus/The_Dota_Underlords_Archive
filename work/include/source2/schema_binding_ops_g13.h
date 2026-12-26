#pragma once
// src: disasm server.dll:0x995a60 / client.dll:0x8e1d30 (244 B x2, ParticleIndex_t schema ops),
//             server.dll:0x6d7860 / client.dll:0x5b9cc0 (292 B, 3 ch x2, constraint_axislimit_t/constraint_breakableparams_t schema ops);
//      reads frozen source2/tier0_memalloc.h read-only.
// Canonical Source 2 schema static helper ops dispatch header.

#include <stddef.h>
#include <stdint.h>
#include <new>

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/schema_query_g13.h"
#include "source2/server_phys_hinge.h"
#include "source2/tier0_memalloc.h"

extern void* GetSchemaStaticBinding(void* pBindingStorage); // src: server.dll:0xbd9e10

struct ParticleIndexBinding_t {
    int32_t m_hParticle;
    int32_t m_nFlags;
    int32_t m_nExtra;

    ParticleIndexBinding_t() : m_hParticle(-1), m_nFlags(0) {}
};
static_assert(sizeof(ParticleIndexBinding_t) == 12, "ParticleIndexBinding_t size");

struct SchemaByteHandle_t {
    uint8_t m_nVal;

    SchemaByteHandle_t() : m_nVal(0xFFu) {}
};
static_assert(sizeof(SchemaByteHandle_t) == 1, "SchemaByteHandle_t size");

struct SchemaIntHandle_t {
    int32_t m_nVal;

    SchemaIntHandle_t() : m_nVal(-1) {}
};
static_assert(sizeof(SchemaIntHandle_t) == 4, "SchemaIntHandle_t size");

extern void* g_pSchemaType_ParticleIndex;
extern uint8_t g_SchemaBinding_ParticleIndex[];
extern void* g_pSchemaType_ConstraintAxisLimit;
extern void* g_pSchemaType_ConstraintBreakableParams;
extern uint8_t g_SchemaBinding_ConstraintParams[];
extern void* g_pSchemaType_ByteHandle;
extern uint8_t g_SchemaBinding_ByteHandle[];
extern void* g_pSchemaType_IntHandle;
extern uint8_t g_SchemaBinding_IntHandle[];

void* SchemaOps_ParticleIndex(int32_t nOp, void* pDst, const void* pSrc);
void* SchemaOps_ConstraintParams(int32_t nOp, void* pDst, const void* pSrc);
void* SchemaOps_ByteHandle(int32_t nOp, void* pDst, const void* pSrc);
void* SchemaOps_IntHandle(int32_t nOp, void* pDst, const void* pSrc);
